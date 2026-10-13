#ifndef CUSTOMS_GENERATOR_H_
#define CUSTOMS_GENERATOR_H_

#include <string>
#include <string_view>

#include "utilities/shell_generator.h"

class customs_generator : public shell_generator<std::string, std::string> {
public:
	customs_generator() = delete;
	~customs_generator() = default;

	explicit customs_generator(std::string_view command_name, std::string_view previous_word, std::string_view prefix)
		: shell_generator(std::string(prefix)), previous_word(previous_word), command_name(command_name) {}

	customs_generator(const customs_generator&) = delete;
	customs_generator& operator=(const customs_generator&) = delete;

	customs_generator(customs_generator&&) = delete;
	customs_generator& operator=(customs_generator&&) = delete;
private:
	std::string_view command_name;
	const std::string previous_word;

	generator_type generate() const override;
};

#endif