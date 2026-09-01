#ifndef TYPED_PARSER_NODE_H_
#define TYPED_PARSER_NODE_H_

#include "parser_node.h"

template<parser_node::parser_node_type parser_node_type_value>
class typed_parser_node : public parser_node {
public:
	static constexpr parser_node::parser_node_type TYPE = parser_node_type_value;

	parser_node::parser_node_type get_type() const override final { return TYPE; };
};
#endif