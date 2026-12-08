#ifndef COMPLETIONS_GENERATOR_H_
#define COMPLETIONS_GENERATOR_H_

#include <string_view>
#include <string>

#include "utilities/generator_base.h"

class completions_generator :
	public generator_base<std::string, std::string> {
public:
	completions_generator() = delete;
	~completions_generator() = default;

	explicit completions_generator(const std::string& prefix) : generator_base(prefix) {}

	completions_generator(const completions_generator&) = delete;
	completions_generator& operator=(const completions_generator&) = delete;

	completions_generator(completions_generator&&) = delete;
	completions_generator& operator=(completions_generator&&) = delete;

private:
	generator_type generate() const override;
};

#endif