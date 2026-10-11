#ifndef COMPLETIONS_GENERATOR_H_
#define COMPLETIONS_GENERATOR_H_

#include <string_view>
#include <string>

#include "utilities/shell_generator.h"

class completions_generator : public shell_generator<std::string, std::string_view> {
public:
	completions_generator() = default;
	~completions_generator() = default;

	explicit completions_generator(const std::string_view prefix) : shell_generator(prefix) {}

	completions_generator(const completions_generator&) = delete;
	completions_generator& operator=(const completions_generator&) = delete;

	completions_generator(completions_generator&&) = delete;
	completions_generator& operator=(completions_generator&&) = delete;
private:

	generator_type generate() const override;
};

#endif