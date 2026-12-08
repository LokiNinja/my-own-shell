#ifndef GENERATOR_BASE_H_
#define GENERATOR_BASE_H_

#include <generator>
#include <string>
#include <optional>
#include <utility>

template <typename T, typename N>
class generator_base {
public:
	using generator_type = std::generator<T>;
	using iterator_type = decltype(std::declval<generator_type&>().begin());

	generator_base() = delete;
	virtual ~generator_base() = default;

	generator_base(const generator_base&) = delete;
	generator_base& operator=(const generator_base&) = delete;

	generator_base(generator_base&&) = delete;
	generator_base& operator=(generator_base&&) = delete;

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
	const N& get_seed() const { return seed; }

	generator_base(N seed) : seed(std::move(seed)) {}

	virtual generator_type generate() const = 0;

private:
	// Workaround for GCC 14.2 libstdc++ std::generator
	// move-assignment bug (PR118196).
	std::optional<generator_type> generator;
	std::optional<iterator_type> current;

	N seed;
};

#endif