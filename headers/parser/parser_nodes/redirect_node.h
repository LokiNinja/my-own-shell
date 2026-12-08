#ifndef REDIRECT_NODE_H_
#define REDIRECT_NODE_H_

#include <string>

#include "typed_parser_node.h"
#include "word.h"

class redirect_node :
	public typed_parser_node<parser_node::parser_node_type::redirect> {
public:
	enum class file_mode {
		truncate,
		append
	};

	enum class standard_streams {
		standard_out = 1,
		standard_error = 2
	};

	redirect_node(parser_node_ptr command, const word& filename,
		int descriptor, file_mode mode) :
		command(std::move(command)), filename(filename),
		descriptor(descriptor), mode(mode) {}

	redirect_node() = delete;
	~redirect_node() = default;

	redirect_node(const redirect_node&) = delete;
	redirect_node& operator=(const redirect_node&) = delete;

	redirect_node(redirect_node&&) = delete;
	redirect_node& operator=(redirect_node&&) = delete;

	void execute(execution_context& context) override;

private:
	parser_node_ptr command;
	word filename;
	int descriptor;
	file_mode mode;
};

#endif