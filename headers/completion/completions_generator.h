#ifndef COMPLETIONS_GENERATOR_H_
#define COMPLETIONS_GENERATOR_H_

#include <generator>
#include <string_view>
#include <optional>
#include <utility>

using generator_type = std::generator<std::string_view>;

using iterator_type = decltype(std::declval<generator_type&>().begin());

class completions_generator {
public:
	completions_generator() = delete;
	~completions_generator() = default;

	explicit completions_generator(const std::string_view prefix) : prefix(prefix), generator(generate()), current(generator->begin()) {}

	completions_generator(const completions_generator&) = delete;
	completions_generator& operator=(const completions_generator&) = delete;

	completions_generator(completions_generator&&) = delete;
	completions_generator& operator=(completions_generator&&) = delete;

	std::optional<std::string_view> next();
	void reset(const std::string_view prefix);

private:
	std::string_view prefix;

	// Workaround for GCC 14.2 libstdc++ std::generator
	// move-assignment bug (PR118196).
	std::optional<generator_type> generator;
	std::optional<iterator_type> current;

	generator_type generate() const;
};

#endif