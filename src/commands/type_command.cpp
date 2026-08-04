
#include <iostream>
#include <cstdlib>
#include <filesystem>

#include "commands/type_command.h"
#include "commands/command_exceptions.h"
#include "commands/command_factory.h"
#include "utilities/string_utilities.h"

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

	if (arguments[1] == command_names::EXIT) {
		std::cout << arguments[1] << " is a shell builtin" << std::endl;
		return;
	}

	bool is_builtin = check_builtins(arguments[1]);

	if (is_builtin)
		return;

	check_path(arguments[1]);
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

void type_command::check_path(const std::string& arg) const {

	const char* raw_path = std::getenv("PATH");

	if (!raw_path)
		return;

	std::string path(raw_path);

	std::vector<std::string> directories = string_utilities::split(path, ':');

	for (std::string& directory : directories) {

		
		if (!fs::exists(directory) || !fs::is_directory(directory))
			continue;

		for (const auto& it : fs::directory_iterator(directory)) {
			
			if (it.path().filename() != arg)
				continue;

			auto permissions = it.status().permissions();

			bool is_executable =	((permissions & fs::perms::owner_exec) != fs::perms::none ||
									(permissions & fs::perms::group_exec) != fs::perms::none ||
									(permissions & fs::perms::others_exec) != fs::perms::none);

			if (!is_executable)
				continue;

			std::cout << arg << " is " << it.path().string() << std::endl;
			return;
		}
	}
	throw command_not_found(arg);
}