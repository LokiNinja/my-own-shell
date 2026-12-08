#ifndef PARSER_H_
#define PARSER_H_

#include <vector>
#include <memory>
#include <optional>

#include "parser/parser_nodes.h"
#include "lexer/tokens.h"

class parser {
public:
	explicit parser(const std::vector<token_ptr>& input) : tokens(input) {}

	parser() = delete;
	~parser() = default;

	parser(const parser&) = delete;
	parser& operator=(const parser&) = delete;

	parser(parser&&) = delete;
	parser& operator=(parser&&) = delete;

	parser_node_ptr parse();

private:
	const std::vector<token_ptr>&  tokens;
	std::size_t token_position = 0;

	void parse_argument(command_node& command);
	void reset_parsing();
	void advance();

	parser_node_ptr parse_command();
	parser_node_ptr parse_command_name();
	parser_node_ptr parse_redirect(parser_node_ptr command, int descriptor);
	parser_node_ptr parse_pipeline(parser_node_ptr initial_command);
	parser_node_ptr parse_run_background(parser_node_ptr command, std::pair<int, int> source_span);


	bool is_end() const;
	bool is_redirect_type(const token& tok) const;
	bool is_literal_type(const token& tok, literal_token::literal_type type) const;

	const token& get_current_token() const;
	std::optional<std::reference_wrapper<const token>> peek() const;

	template<typename T>
		requires std::derived_from<T, token>
	const T& get_current_token_as() const;
};

#endif