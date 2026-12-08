#include <stdexcept>

#include "variables/variable_registry.h"

void variable_registry::add_variable(const std::string& name, const std::string& value) {

	if (!std::regex_search(name, VARIABLE_REGEX)) {
		throw std::runtime_error("invalid variable name");
	}

	add(name, value);
}