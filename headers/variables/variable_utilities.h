#ifndef VARIABLE_UTILITIES_H_
#define VARIABLE_UTILITIES_H_

#include <string>
#include <vector>
#include <optional>

#include "word.h"

namespace variable_utilities {
	std::optional<std::string> expand(const word& to_expand);
	std::vector<std::string> expand_all(const std::vector<word>& words);
}

#endif