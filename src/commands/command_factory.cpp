
#include <algorithm>

#include "commands/command_factory.h"
#include "commands/command_exceptions.h"
#include "commands/command.h"


std::optional<command_ptr> command_factory::get(const std::string& command_name) const {
	
	auto it = command_registry.find(command_name);
	
	if (it == command_registry.end())
		return std::nullopt;

	return it->second();
}

void command_factory::register_command(const std::string_view command_name, command_creator creator) {
	command_registry[command_name] = creator;
}

std::vector<std::string_view> command_factory::get_command_names() const {

	std::vector<std::string_view> command_names(command_registry.size() + 1);

	std::transform(command_registry.begin(), command_registry.end(), command_names.begin(), [](const auto entry) -> std::string_view {
		return entry.first;
	});

	command_names.back() = EXIT;

	return command_names;
}
