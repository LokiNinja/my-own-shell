#ifndef PARSER_H_
#define PARSER_H_

#include <vector>
#include <memory>

#include "parser_nodes/parser_node.h"
#include "lexer/tokens/token.h"

class word;

class parser {

public:
	parser() = delete;
	~parser() = default;

	parser(const parser&) = delete;
	parser& operator=(const parser&) = delete;

	parser(parser&&) = delete;
	parser& operator=(parser&&) = delete;

	explicit parser(const std::vector<token_ptr>& input) : tokens(input) {}

	parser_node_ptr parse();
private:
	const std::vector<token_ptr>&  tokens;
	std::size_t token_position = 0;

	void reset_parsing();
	bool is_end() const;
	parser_node_ptr parse_expression();
	parser_node_ptr parse_command();
	parser_node_ptr parse_stdout_redirect(parser_node_ptr command);
	const token& get_current_token() const;

	template<typename T>
		requires std::derived_from<T, token>
	const T& get_current_token_as() const;
};

#endif