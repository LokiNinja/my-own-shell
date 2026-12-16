

#include <unistd.h>
#include <iostream>

#include "parser/parser_nodes/run_background_node.h"
#include "execution/execution_context.h"
#include "execution/external_command_runner.h"
#include "execution/background_registry.h"

void run_background_node::execute(execution_context& context) {

	context.is_background = true;
	context.process_id = -1;

	auto& registry = background_registry::instance();

	node->execute(context);

	context.is_background = false;

	if (context.process_id == -1) {
		return;
	}

	std::string command = context.source.substr(span.first, span.second - span.first - 1);

	const auto& job = registry.add_job(context.process_id, command);
	
	std::cout << "[" << job.id << "] " << job.pid << std::endl;
}