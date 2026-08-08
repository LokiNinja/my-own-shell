
#include <filesystem>
#include <iostream>

#include "commands/builtins/pwd_command.h"
#include "commands/command_factory.h"

namespace fs = std::filesystem;

namespace {
	bool registered = []() -> bool {
		command_factory::instance().register_command(pwd_command::NAME, []() -> command_ptr<> { return std::make_unique<pwd_command>(); });
		return true;
	}();
}

void pwd_command::run(const std::vector<std::string>& arguments) {
	std::cout << fs::current_path().string() << std::endl;
}