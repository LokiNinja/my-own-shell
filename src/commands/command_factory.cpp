
#include <algorithm>

#include "commands/command_factory.h"
#include "commands/command_exceptions.h"
#include "commands/command.h"

std::vector<std::string_view> command_factory::get_command_names() const {
	std::vector<std::string_view> command_names(registry.size() + 1);
	
	std::transform(registry.begin(), registry.end(), command_names.begin(), [](const auto entry) -> std::string_view {
		return entry.first;
	});

	command_names.back() = EXIT;

	return command_names;
}

//TODO: optional
command_ptr  command_factory::get_command(std::string_view command_name) const {
	auto creator = get(command_name);

	if (!creator) {
		return nullptr;
	}

	return (*creator)();
}
