

#include "parser/parser_nodes/command_node.h"
#include "execution/external_command_runner.h"
#include "execution/execution_context.h"
#include "execution/external_command.h"
#include "commands/command_factory.h"
#include "posix/process_output.h"

void command_node::execute(execution_context& context) {
	
	auto to_execute = command_factory::instance().get_command(arguments[0]);

	external_command_runner::wait_mode wait_mode = context.is_background ?
		external_command_runner::wait_mode::no_wait :
		external_command_runner::wait_mode::wait;

	if (!to_execute) {

		external_command to_run(std::move(arguments));

		context.process_id = external_command_runner::try_run(to_run, {}, wait_mode);

		return;
	}

	if (context.is_background) {
		context.process_id = external_command_runner::try_run([&]() {
			to_execute->run(arguments);
		}, {}, wait_mode);
		
		return;
	}

	to_execute->run(arguments);
}