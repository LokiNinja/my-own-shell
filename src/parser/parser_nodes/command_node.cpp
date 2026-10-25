

#include "parser/parser_nodes/command_node.h"
#include "execution/external_command_runner.h"
#include "commands/command_factory.h"

void command_node::execute() {
	
	auto to_execute = command_factory::instance().get_command(arguments[0]);

	if (!to_execute) {
		external_command_runner::try_run(arguments);
		return;
	}
	
	to_execute->run(arguments);
}