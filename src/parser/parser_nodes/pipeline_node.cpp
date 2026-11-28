#include <stdexcept>

#include "parser/parser_nodes/pipeline_node.h"
#include "execution/external_command_runner.h"


void pipeline_node::execute(execution_context& context) {

	if (pipeline.size() != 2) {
		throw std::runtime_error("incorrect number of pipeline commands");
	}

	auto command_1 = [&]() {
		pipeline[0]->execute(context);
	};

	auto command_2 = [&]() {
		pipeline[1]->execute(context);
	};

	external_command_runner::run_pipeline(command_1, command_2);
}