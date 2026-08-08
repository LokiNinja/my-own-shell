
#include <filesystem>
#include <iostream>
#include <cstdlib>

#include "commands/builtins/cd_command.h"
#include "commands/command_factory.h"
#include "commands/command_exceptions.h"

namespace fs = std::filesystem;

namespace {
	bool registered = []() -> bool {
		command_factory::instance().register_command(cd_command::NAME, []() -> command_ptr<> { return std::make_unique<cd_command>(); });
		return true;
	}();
}

void cd_command::run(const std::vector<std::string>& arguments) {
	
	if (arguments.size() != 2)
		throw invalid_argument_count(NAME, { "directory" });

	std::string directory = arguments[1];
	
	try {
		if (arguments[1][0] == '~') {
			
			const char* home_directory = std::getenv("HOME");
			
			if (!home_directory)
				throw command_error(std::string(NAME) + ": HOME is not set");
				
			directory = home_directory;
		}
		fs::current_path(directory);
	}
	catch (const fs::filesystem_error& ex) {
		throw command_error("cd: " + arguments[1] + ": No such file or directory");
	}
}