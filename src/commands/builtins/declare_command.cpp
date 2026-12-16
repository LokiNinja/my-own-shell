#include <memory>
#include <iostream>
#include <stdexcept>

#include "commands/builtins/declare_command.h"
#include "commands/command_factory.h"
#include "commands/command_exceptions.h"
#include "variables/variable_registry.h"
#include "utilities/string_utilities.h"

namespace {
	bool registered = []() -> bool {
		command_factory::instance().add(declare_command::NAME, []() -> command_ptr { return std::make_unique<declare_command>(); });
		return true;
	}();
}

void declare_command::run(const std::vector<std::string>& arguments) {
	size_t arg_pos = 1;

	while (arg_pos < arguments.size()) {
	
		if (arguments[arg_pos] == flags::PRINT) {
			print_variable(arg_pos, arguments);
		}
		else {
			declare_variable(arg_pos, arguments);
		}
	}
}

void declare_command::print_variable(size_t& arg_pos, const std::vector<std::string>& arguments) const {

	if (arg_pos + 1 >= arguments.size()) {
		throw invalid_arguments(NAME, { flags::PRINT, "variable" });
	}

	arg_pos++;

	auto var = variable_registry::instance().get(arguments[arg_pos]);

	if (!var) {
		std::cout << NAME << ": " << arguments[arg_pos] << ": not found" << std::endl;
	}
	else {
		std::cout << NAME << " -- " << arguments[arg_pos] << "=\"" << *var << "\"" << std::endl;
	}
	
	arg_pos++;
}

void declare_command::declare_variable(size_t& arg_pos, const std::vector<std::string>& arguments) const {
	std::vector<std::string> split = string_utilities::split(arguments[arg_pos], '=');

	if (split.size() != 2) {
		std::cout << NAME << ": " << arguments[arg_pos] << " not a valid assignment" << std::endl;
		arg_pos++;
		return;
	}

	try {
		variable_registry::instance().add_variable(split[0], split[1]);
	}
	catch(std::exception& e) {
		std::cout << NAME << ": `" << arguments[arg_pos] << "': not a valid identifier" << std::endl;
	}
	arg_pos++;
}