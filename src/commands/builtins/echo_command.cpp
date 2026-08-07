
#include <iostream>

#include "commands/builtins/echo_command.h"
#include "utilities/string_utilities.h"
#include "commands/command_factory.h"

namespace {
	bool registered = []() -> bool{
		command_factory::instance().register_command(command_names::ECHO, []() -> command_ptr<command> { return std::make_unique<echo_command>(); });
		return true;
	}();
}


void echo_command::run(const std::vector<std::string>& arguments) {

	auto it = arguments.begin() + 1;

	std::string to_echo = string_utilities::join(it, arguments.end(), ' ');

	std::cout << to_echo << std::endl;
}