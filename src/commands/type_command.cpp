
#include <iostream>

#include "commands/type_command.h"
#include "commands/command_exceptions.h"
#include "commands/command_factory.h"

namespace {
	bool registered = []() -> bool {
		command_factory::instance().register_command(command_names::TYPE, []() -> command_ptr<command> { return std::make_unique<type_command>(); });
		return true;
	}();
}

void type_command::run(const std::vector<std::string>& arguments) {

	if (arguments.size() != 2)
		throw command_usage_error("invalid arguments. usage: type <arg1>");

	if (arguments[1] == command_names::EXIT) {
		std::cout << arguments[1] << " is a shell builtin" << std::endl;
		return;
	}

	auto command = command_factory::instance().get(arguments[1]);
	
	std::cout << arguments[1] << " is a shell builtin" << std::endl;
}