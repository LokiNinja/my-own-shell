
#include <exception>

#include "parser/parser.h"
#include "parser/parser_nodes.h"
#include "lexer/tokens.h"

parser_node_ptr parser::parse() {
	
	reset_parsing();

	if (is_end()) {
		throw std::runtime_error("empty token stream");
	}

	auto root = parse_expression();

	if (!is_end()) {
		throw std::runtime_error("unexpected token");
	}

	return root;
}

parser_node_ptr parser::parse_expression() {

	auto root = parse_command();

	if (!is_end() && get_current_token().get_type() == stdout_redirect::TYPE) {
		root = parse_stdout_redirect(std::move(root));
	}

	return root;
}

parser_node_ptr parser::parse_command() {

	auto& command_name = get_current_token_as<word>();

	auto root = std::make_unique<command_node>(command_name.get_value());
	
	token_position++;

	while (!is_end() && get_current_token().get_type() == word::TYPE) {
		auto& token = get_current_token_as<word>();
		root->add_argument(token.get_value());
		token_position++;
	}
	
	return root;
}

parser_node_ptr parser::parse_stdout_redirect(parser_node_ptr command) {

	token_position++;

	if (is_end()) {
		throw std::runtime_error("unexpected end of stream");
	}

	auto& filename = get_current_token_as<word>();

	token_position++;

	return std::make_unique<stdout_redirect_node>(std::move(command), filename.get_value());
}

void parser::reset_parsing() {

	token_position = 0;
}

bool parser::is_end() const {
	return token_position >= tokens.size();
}

const token& parser::get_current_token() const {
	return *tokens[token_position];
}

template<typename T>
	requires std::derived_from<T, token>
const T& parser::get_current_token_as() const {
	const token& current_token = get_current_token();

	if (current_token.get_type() != T::TYPE) {
		throw std::runtime_error("unexpected token type");
	}

	return static_cast<const T&>(current_token);
}