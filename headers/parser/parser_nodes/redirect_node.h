#ifndef REDIRECT_NODE_H_
#define REDIRECT_NODE_H_

#include <string>

#include "typed_parser_node.h"

class redirect_node : public typed_parser_node<parser_node::parser_node_type::redirect> {
public:

	enum file_mode {
		truncate,
		append
	};

	enum standard_streams {
		standard_out = 1,
		standard_error = 2
	};

	redirect_node(parser_node_ptr command, const std::string& filename, int descriptor, file_mode mode)
		: command(std::move(command)), filename(filename), descriptor(descriptor), mode(mode) {}

	redirect_node() = delete;
	~redirect_node() = default;

	redirect_node(const redirect_node&) = delete;
	redirect_node& operator=(const redirect_node&) = delete;

	redirect_node(redirect_node&&) = delete;
	redirect_node& operator=(redirect_node&&) = delete;

	void execute() override;

private:
	parser_node_ptr command;
	const std::string filename;
	int descriptor;
	file_mode mode;

	static constexpr int STDOUT_DESCRIPTOR = 1;
};

#endif