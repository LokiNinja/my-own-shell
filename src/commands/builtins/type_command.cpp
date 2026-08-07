
#include <iostream>
#include <cstdlib>
#include <filesystem>

#include "commands/builtins/type_command.h"
#include "commands/command_exceptions.h"
#include "commands/command_factory.h"
#include "utilities/string_utilities.h"
#include "utilities/file_utilities.h"

namespace fs = std::filesystem;

namespace {
	bool registered = []() -> bool {
		command_factory::instance().register_command(command_names::TYPE, []() -> command_ptr<command> { return std::make_unique<type_command>(); });
		return true;
	}();
}

void type_command::run(const std::vector<std::string>& arguments) {

	if (arguments.size() != 2)
		throw command_usage_error("invalid arguments. usage: type <arg1>");

	bool is_builtin = check_builtins(arguments[1]);

	if (is_builtin)
		return;

	auto file_path = file_utilities::find_in_path(arguments[1], file_utilities::IS_EXECUTABLE);

	if (file_path) {
		std::cout << arguments[1] << " is " << file_path.value() << std::endl;
		return;
	}

	throw command_not_found(arguments[1]);
}

bool type_command::check_builtins(const std::string& arg) const {

	if (arg == command_names::EXIT) {
		std::cout << arg << " is a shell builtin" << std::endl;
		return true;
	}

	try {
		auto command = command_factory::instance().get(arg);
	}
	catch (const command_not_found& ex) {
		return false;
	}

	std::cout << arg << " is a shell builtin" << std::endl;
	return true;
}

