#ifndef SHELL_GENERATOR_H_
#define SHELL_GENERATOR_H_
#include <generator>
#include <string>
#include <optional>
#include <utility>

template <typename T, typename N>
class shell_generator {
public:

	using generator_type = std::generator<T>;

	using iterator_type = decltype(std::declval<generator_type&>().begin());

	shell_generator() = delete;
	virtual ~shell_generator() = default;

	shell_generator(const shell_generator&) = delete;
	shell_generator& operator=(const shell_generator&) = delete;

	shell_generator(shell_generator&&) = delete;
	shell_generator& operator=(shell_generator&&) = delete;

	std::optional<T> next() {

		if (!generator) {
			reset(seed);
		}

		if (*current == generator->end()) {
			return std::nullopt;
		}

		auto result = **current;
		(*current)++;

		return result;
	}

	void reset(N seed_value) {
		// Workaround for GCC 14.2 libstdc++ std::generator
		// move-assignment bug (PR118196).
		current.reset();
		generator.reset();

		seed = std::move(seed_value);

		generator.emplace(generate());
		current.emplace(generator->begin());
	}

protected:
	virtual generator_type generate() const = 0;

	shell_generator(N seed) : seed(std::move(seed)) {}

	const N& get_seed() const { return seed; }

private:
	// Workaround for GCC 14.2 libstdc++ std::generator
	// move-assignment bug (PR118196).
	std::optional<generator_type> generator;
	std::optional<iterator_type> current;

	N seed;
};

#endif