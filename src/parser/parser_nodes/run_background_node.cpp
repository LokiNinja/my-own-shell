

#include <unistd.h>

#include "parser/parser_nodes/run_background_node.h"
#include "execution/execution_context.h"
#include "execution/external_command_runner.h"
#include "execution/background_registry.h"

void run_background_node::execute(execution_context& context) {

	context.is_background = true;

	auto& registry = background_registry::instance();

	node->execute(context);

	std::string_view command = context.source.substr(span.first, span.second - span.first);

	auto local_id = registry.add_job(context.process_id, command);
	
	registry.print_spawn(local_id);
}