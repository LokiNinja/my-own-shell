#ifndef RUN_BACKGROUND_NODE_H_
#define RUN_BACKGROUND_NODE_H_

#include <utility>

#include "typed_parser_node.h"

class run_background_node;

using run_background_ptr = std::unique_ptr<run_background_node>;
using source_span = std::pair<size_t, size_t>;

class run_background_node : public typed_parser_node<parser_node::parser_node_type::run_background> {
public:

	run_background_node(parser_node_ptr node, source_span span) : node(std::move(node)), span(span) {}

	run_background_node() = delete;
	~run_background_node() = default;

	run_background_node(const run_background_node&) = delete;
	run_background_node& operator=(const run_background_node&) = delete;

	run_background_node(run_background_node&&) = delete;
	run_background_node& operator=(run_background_node&&) = delete;

	void execute(execution_context& context) override;

private:
	parser_node_ptr node;
	source_span span;
};


#endif