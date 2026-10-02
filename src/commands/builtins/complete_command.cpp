
#include "commands/builtins/complete_command.h"
#include "commands/command_factory.h"
#include "commands/command_exceptions.h"

#include <type_traits>
#include <iostream>

namespace {
	bool registered = []() -> bool {
		command_factory::instance().register_command(complete_command::NAME, []() -> command_ptr { return std::make_unique<complete_command>(); });
		return true;
	}();
};

void complete_command::run(const std::vector<std::string>& arguments) {

	for (size_t arg_pos = 1; arg_pos < arguments.size(); arg_pos++) {

		std::string current_arg = arguments[arg_pos];

		if (current_arg == "-p") {
			arg_pos++;
			
			if (arg_pos >= arguments.size())
				throw invalid_argument_count(NAME, { "-p", "alias" });

			print(arguments[arg_pos]);

			break;
		}
	}
}

void complete_command::print(const std::string& completion_name) const {

	std::cout << NAME << ": " << completion_name << ": no completion specification" << std::endl;
}