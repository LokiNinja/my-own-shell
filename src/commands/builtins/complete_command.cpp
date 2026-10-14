
#include "commands/builtins/complete_command.h"
#include "commands/command_factory.h"
#include "commands/command_exceptions.h"
#include "completion/completion_registry.h"

#include <type_traits>
#include <iostream>
#include <algorithm>

namespace {
	bool registered = []() -> bool {
		command_factory::instance().register_command(complete_command::NAME, []() -> command_ptr { return std::make_unique<complete_command>(); });
		return true;
	}();
};


void complete_command::run(const std::vector<std::string>& arguments) {

	size_t arg_pos = 0;

	while (arg_pos < arguments.size() && !std::ranges::contains(flags::ALL, arguments[arg_pos])) {
		arg_pos++;
	}

	if (arguments[arg_pos] == flags::PRINT) {
		print(arg_pos, arguments);
	}
	else if (arguments[arg_pos] == flags::COMPLETE) {
		add_completion(arg_pos, arguments);
	}
	else if (arguments[arg_pos] == flags::REMOVE) {
		remove_completion(arg_pos, arguments);
	}

}

void complete_command::print(size_t arg_pos, const std::vector<std::string>& arguments) const {

	if (arg_pos + 1 >= arguments.size()) {
		throw invalid_argument_count(NAME, { flags::PRINT, "alias..." });
	}

	arg_pos++;

	while (arg_pos < arguments.size()) {

		auto script = completion_registry::instance().get(arguments[arg_pos]);

		if (script) {
			std::cout << NAME << " -C \'" << *script << "\' " << arguments[arg_pos] << std::endl;
		}
		else {
			std::cout << NAME << ": " << arguments[arg_pos] << ": no completion specification" << std::endl;
		}

		arg_pos++;
	}
}

void complete_command::add_completion(size_t arg_pos, const std::vector<std::string>& arguments) const {

	if (arg_pos + 2 >= arguments.size()) {
		throw invalid_argument_count(NAME, { flags::COMPLETE, "script", "alias..." });
	}

	arg_pos++;

	std::string script_path = arguments[arg_pos];

	arg_pos++;

	while (arg_pos < arguments.size()) {
		completion_registry::instance().register_completion(arguments[arg_pos], script_path);
		arg_pos++;
	}
}

void  complete_command::remove_completion(size_t arg_pos, const std::vector<std::string>& arguments) const {

	if (arg_pos + 1 >= arguments.size()) {
		throw invalid_argument_count(NAME, { flags::REMOVE, "alias..." });
	}

	arg_pos++;

	while (arg_pos < arguments.size()) {

		completion_registry::instance().remove_completion(arguments[arg_pos]);

		arg_pos++;
	}
}