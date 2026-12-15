
#include <ranges>
#include <variant>
#include <stdexcept>

#include "utilities/string_utilities.h"
#include "variables/variable_registry.h"
#include "variables/variable_utilities.h"

namespace variable_utilities {
	std::string expand(const word& to_expand) {
		
		auto expanded_word = to_expand
			| std::views::transform([](const segment& seg) -> std::string {
				if (const auto* variable = std::get_if<variable_segment>(&seg)) {

					auto value = variable_registry::instance().get(variable->name);

					if (!value || (*value).empty()) {
						return "";
					}

					return *value;
				}
				return std::get<text_segment>(seg).value;
			})
			| std::ranges::to<std::vector>();

		return string_utilities::join(expanded_word.begin(), expanded_word.end(), "");
	}

	std::vector<std::string> expand_all(const std::vector<word>& words) {
		return words
			| std::views::transform(expand)
			| std::ranges::to<std::vector>();
	}
}