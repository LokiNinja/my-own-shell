
#include "commands/command_factory.h"
#include "commands/command_names.h"
#include "commands/echo_command.h"
#include "commands/command_exceptions.h"


command_ptr<command> command_factory::get(const std::string& command_name) const {
	
	auto it = command_registry.find(command_name);
	
	if (it == command_registry.end())
		throw command_not_found(command_name);

	return it->second();
}

void command_factory::register_command(const std::string_view command_name, command_creator creator) {
	command_registry[command_name] = creator;
}

