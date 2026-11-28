#ifndef NODE_LIST_NODE_H_
#define NODE_LIST_NODE_H_

#include <memory>

#include "typed_parser_node.h"

class node_list_node;

using node_list_ptr = std::unique_ptr<node_list_node>;

class node_list_node : public typed_parser_node<parser_node::parser_node_type::node_list> {
public:

    node_list_node() = default;
    ~node_list_node() = default;

    node_list_node(const node_list_node&) = delete;
    node_list_node& operator=(const node_list_node&) = delete;

    node_list_node(node_list_node&&) = delete;
    node_list_node& operator=(node_list_node&&) = delete;

    void execute(execution_context& context) override;

    void add_node(parser_node_ptr node_ptr) {
        nodes.push_back(std::move(node_ptr));
    }

private:
    std::vector<parser_node_ptr> nodes;
};

#endif