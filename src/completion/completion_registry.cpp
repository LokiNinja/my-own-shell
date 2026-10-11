
#include "completion/completion_registry.h"

std::optional<std::string_view> completion_registry::get(std::string_view completion_alias) const {
	
	auto it = completions.find(std::string(completion_alias));

	if (it == completions.end())
		return std::nullopt;

	return it->second;
}

void completion_registry::register_completion(const std::string& completion_alias, const std::string& script) {
	completions[completion_alias] = script;
}