#ifndef COMMAND_NODE_H_
#define COMMAND_NODE_H_

#include "typed_parser_node.h"

class command_node;

using command_node_ptr = std::unique_ptr<command_node>;

class command_node : public typed_parser_node<parser_node::parser_node_type::command> {
public:
	explicit command_node(const std::string& base_command) { add_argument(base_command); }

	command_node() = delete;
	~command_node() = default;

	command_node(const command_node&) = delete;
	command_node& operator=(const command_node&) = delete;

	command_node(command_node&&) = delete;
	command_node& operator=(command_node&&) = delete;

	void execute(execution_context& context) override;

	void add_argument(const std::string& argument) { arguments.push_back(argument); }

private:
	std::vector<std::string> arguments;
};

#endif