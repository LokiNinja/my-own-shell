#ifndef COMMAND_NODE_H_
#define COMMAND_NODE_H_

#include "typed_parser_node.h"
#include "lexer/tokens.h"
#include "word.h"

class command_node :
	public typed_parser_node<parser_node::parser_node_type::command> {
public:
	explicit command_node(const word& name) { add_argument(name); }

	command_node() = delete;
	~command_node() = default;

	command_node(const command_node&) = delete;
	command_node& operator=(const command_node&) = delete;

	command_node(command_node&&) = delete;
	command_node& operator=(command_node&&) = delete;

	void execute(execution_context& context) override;
	void add_argument(const word& arg);

private:
	std::vector<word> arguments;
};

#endif