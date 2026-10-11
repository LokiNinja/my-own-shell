#ifndef CUSTOMS_GENERATOR_H_
#define CUSTOMS_GENERATOR_H_


#include "utilities/shell_generator.h"

class customs_generator : public shell_generator<std::string, std::string_view> {
public:
	customs_generator() = default;
	~customs_generator() = default;

	explicit customs_generator(std::string_view script, const std::string_view prefix) : shell_generator(prefix), script(script) {}

	customs_generator(const customs_generator&) = delete;
	customs_generator& operator=(const customs_generator&) = delete;

	customs_generator(customs_generator&&) = delete;
	customs_generator& operator=(customs_generator&&) = delete;
private:
	std::string_view script;

	generator_type generate() const override;
};

#endif