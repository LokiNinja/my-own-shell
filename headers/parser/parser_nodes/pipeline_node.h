#ifndef PIPELINE_NODE_H_
#define PIPELINE_NODE_H_

#include <vector>

#include "typed_parser_node.h"

class pipeline_node :
	public typed_parser_node<parser_node::parser_node_type::pipeline> {
public:
	explicit pipeline_node(parser_node_ptr initial_command) {
		add_stage(std::move(initial_command));
	}

	pipeline_node() = delete;
	~pipeline_node() = default;

	pipeline_node(const pipeline_node&) = delete;
	pipeline_node& operator=(const pipeline_node&) = delete;

	pipeline_node(pipeline_node&&) = delete;
	pipeline_node& operator=(pipeline_node&&) = delete;

	void add_stage(parser_node_ptr next_command) {
		pipeline.push_back(std::move(next_command));
	}

	void execute(execution_context& context) override;

private:
	std::vector<parser_node_ptr> pipeline;
};

#endif