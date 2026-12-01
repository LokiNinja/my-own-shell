#include <memory>
#include <iostream>

#include "commands/builtins/declare_command.h"
#include "commands/command_factory.h"
#include "commands/command_exceptions.h"
#include "variables/variable_registry.h"

namespace {
	bool registered = []() -> bool {
		command_factory::instance().add(declare_command::NAME, []() -> command_ptr { return std::make_unique<declare_command>(); });
		return true;
	}();
}

void declare_command::run(const std::vector<std::string>& arguments) {
	size_t arg_pos = 0;

	while (arg_pos < arguments.size() && !std::ranges::contains(flags::ALL, arguments[arg_pos])) {
		arg_pos++;
	}

	if (arg_pos == arguments.size())
		return;

	if (arguments[arg_pos] == flags::PRINT) {
		print_variable(arg_pos, arguments);
	}
}

void declare_command::print_variable(size_t arg_pos, const std::vector<std::string>& arguments) const {

	if (arg_pos + 1 >= arguments.size()) {
		throw invalid_arguments(NAME, { flags::PRINT, "variable" });
	}

	arg_pos++;

	auto& registry = variable_registry::instance();
	auto var = registry.get(arguments[arg_pos]);

	if (!var) {
		std::cout << NAME << ": " << arguments[arg_pos] << ": not found" << std::endl;
	}

	arg_pos++;
}