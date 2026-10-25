
#include "parser/parser_nodes/node_list_node.h"

void node_list_node::execute() {

	for (auto& node : nodes) {
		node->execute();
	}
}