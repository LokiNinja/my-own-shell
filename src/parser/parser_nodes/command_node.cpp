#include <ranges>

#include "parser/parser_nodes/command_node.h"
#include "execution/external_command_runner.h"
#include "execution/execution_context.h"
#include "execution/external_command.h"
#include "commands/command_factory.h"
#include "variables/variable_registry.h"
#include "variables/variable_utilities.h"
#include "posix/process_output.h"

void command_node::execute(execution_context& context) {
	auto base_command_name = variable_utilities::expand(arguments[0]);
	auto command_to_execute = command_factory::instance().get_command(base_command_name);
	auto expanded_arguments = variable_utilities::expand_all(arguments);
	auto filtered = expanded_arguments 
		| std::views::filter([](const std::string& value) {
			return !value.empty();
		})
		| std::ranges::to<std::vector>();

	process_output::wait_mode wait_mode = context.is_background ?
		process_output::wait_mode::no_wait :
		process_output::wait_mode::wait;

	if (!command_to_execute) {
		external_command to_run(std::move(filtered));
		context.process_id = external_command_runner::run(to_run, {}, wait_mode);
		return;
	}

	if (context.is_background) {
		context.process_id = external_command_runner::run([&]() {
			command_to_execute->run(filtered);
		}, {}, wait_mode);
		return;
	}

	command_to_execute->run(filtered);
}

void command_node::add_argument(const word& argument) {
	arguments.push_back(argument);
}