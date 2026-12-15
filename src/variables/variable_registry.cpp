#include <stdexcept>

#include "variables/variable_registry.h"

void variable_registry::add_variable(const std::string& name, const std::string& value) {

	if (!is_valid_name(name)) {
		throw std::runtime_error("invalid variable name");
	}

	add(name, value);
}

bool variable_registry::is_valid_name(const std::string& name) const {
	return std::regex_search(name, VARIABLE_REGEX);
}