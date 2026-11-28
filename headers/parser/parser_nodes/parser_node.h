#ifndef PARSER_NODE_H_
#define PARSER_NODE_H_

#include <memory>
#include <vector>

#include "execution/execution_context.h"

class parser_node;

using parser_node_ptr = std::unique_ptr<parser_node>;

class parser_node {
public:
	enum class parser_node_type {
		command,
		redirect,
		node_list,
		run_background,
		pipeline
	};


	virtual ~parser_node() = default;

	parser_node(const parser_node&) = delete;
	parser_node& operator=(const parser_node&) = delete;

	parser_node(parser_node&&) = delete;
	parser_node& operator=(parser_node&&) = delete;

	virtual void execute(execution_context& context) = 0;
	virtual parser_node_type get_type() const = 0;

protected:
	parser_node() = default;
};

#endif