
#include "parser/parser_nodes/node_list_node.h"

void node_list_node::execute(execution_context& context) {

	for (auto& node : nodes) {
		node->execute(context);
	}
}