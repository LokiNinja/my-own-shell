
#include <ranges>
#include <variant>
#include <stdexcept>

#include "utilities/string_utilities.h"
#include "variables/variable_registry.h"
#include "variables/variable_utilities.h"

namespace {
	bool preserve_empty(const word& to_expand) {
		return std::ranges::any_of(to_expand, [](const segment& seg) {
			return std::holds_alternative<text_segment>(seg);
		});
	}
}

namespace variable_utilities {
	std::optional<std::string> expand(const word& to_expand) {
		
		auto expanded_word = to_expand
			| std::views::transform([](const segment& seg) -> std::string {
				if (const auto* variable = std::get_if<variable_segment>(&seg)) {

					return variable_registry::instance()
						.get(variable->name).value_or("");
				}
				return std::get<text_segment>(seg).value;
			})
			| std::ranges::to<std::vector>();

		auto result = string_utilities::join(expanded_word.begin(), expanded_word.end(), "");

		if (result.empty() && !preserve_empty(to_expand)) {
			return std::nullopt;
		}

		return result;
	}

	std::vector<std::string> expand_all(const std::vector<word>& words) {
		return words
			| std::views::transform(expand)
			| std::views::filter([](const auto& value) {
					return value.has_value();
				})
			| std::views::transform([](auto value) {
					return std::move(value).value();
				})
			| std::ranges::to<std::vector>();
	}
}