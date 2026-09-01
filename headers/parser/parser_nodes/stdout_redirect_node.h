#ifndef STDOUT_REDIRECT_NODE_H_
#define STDOUT_REDIRECT_NODE_H_

#include <string>

#include "typed_parser_node.h"

class stdout_redirect_node : public typed_parser_node<parser_node::parser_node_type::stdout_redirect> {
public:

	stdout_redirect_node(parser_node_ptr command, const std::string& filename)
		: command(std::move(command)), filename(filename) {}

	stdout_redirect_node() = delete;
	~stdout_redirect_node() = default;

	stdout_redirect_node(const stdout_redirect_node&) = delete;
	stdout_redirect_node& operator=(const stdout_redirect_node&) = delete;

	stdout_redirect_node(stdout_redirect_node&&) = delete;
	stdout_redirect_node& operator=(stdout_redirect_node&&) = delete;

	void execute() override;

private:
	parser_node_ptr command;
	const std::string filename;

	static constexpr int STDOUT_DESCRIPTOR = 1;
};

#endif