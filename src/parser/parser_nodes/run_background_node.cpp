

#include <unistd.h>

#include "parser/parser_nodes/run_background_node.h"
#include "execution/scoped_execution_context.h"
#include "execution/external_command_runner.h"

void run_background_node::execute() {

	scoped_execution_context context(external_command_runner::execution_mode::background);

	node->execute();
}