#include <algorithm>
#include <iterator>

#include "parser/parser_nodes/pipeline_node.h"
#include "execution/external_command_runner.h"


void pipeline_node::execute(execution_context& context) {

	std::vector<executable> commands;
	commands.reserve(pipeline.size());

	std::transform(pipeline.begin(), pipeline.end(), std::back_inserter(commands), [&context](const auto& entry) -> executable {
		return [&context, &entry]() {
			entry->execute(context);
		};
	});

	external_command_runner::run_pipeline(commands);
}