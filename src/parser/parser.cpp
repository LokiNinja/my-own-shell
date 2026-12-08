
#include <stdexcept>
#include <optional>
#include <memory>
#include <algorithm>
#include <utility>

#include "parser/parser.h"
#include "parser/parser_nodes.h"
#include "utilities/enum_utilities.h"
#include "constants.h"

parser_node_ptr parser::parse() {

	reset_parsing();

	if (is_end()) {
		throw std::runtime_error("empty token stream");
	}

	node_list_ptr root = std::make_unique<node_list_node>();

	while (!is_end()) {

		const size_t start_pos = get_current_token().get_start();
		auto next_command = parse_command();

		if (!is_end() 
			&& is_literal_type(get_current_token(), literal_token::literal_type::pipe)) {
			
			next_command = parse_pipeline(std::move(next_command));
		}
		else if (!is_end() 
			&& is_literal_type(get_current_token(), literal_token::literal_type::run_background)) {
			
			next_command = parse_run_background(std::move(next_command),
				std::pair(start_pos, get_current_token().get_end()));
		}

		root->add_node(std::move(next_command));
	}

	return root;
}

parser_node_ptr parser::parse_command() {
	auto root = parse_command_name();
	command_node& command = static_cast<command_node&>(*root);

	while (!is_end() 
		&& std::ranges::none_of(constants::COMMAND_LIST_DELIMETERS,[&](auto type) {
		return is_literal_type(get_current_token(), type); 
	})) {

		if (get_current_token().get_type() == word_token::TYPE) {

			const word_token& word = get_current_token_as<word_token>();

			if (auto next_token = peek(); next_token 
				&& word.is_integer() 
				&& is_redirect_type(next_token->get())) {
				
				advance();
				
				std::string integer = std::get<text_segment>(word.get_word()[0]).value;
				root = parse_redirect(std::move(root), std::stoi(integer));
			}
			else {
				parse_argument(command);
			}

		}
		else if (is_redirect_type(get_current_token())) {
			root = parse_redirect(std::move(root),
				std::to_underlying(redirect_node::standard_streams::standard_out));
		}
		else if (get_current_token().get_type() == word_token::TYPE) {
			parse_argument(command);
		}
		else {
			throw std::runtime_error("unexpected token type");
		}
	}

	return root;
}

parser_node_ptr parser::parse_command_name() {
	auto& command_name = get_current_token_as<word_token>().get_word();
	
	advance();	
	
	return std::make_unique<command_node>(command_name);;
}

void parser::parse_argument(command_node& command) {

	if (get_current_token().get_type() == word_token::TYPE) {
		
		auto& token = get_current_token_as<word_token>();
		command.add_argument(token.get_word());
	}
	else {
		throw std::runtime_error("unexpected token type");
	}

	advance();
}

parser_node_ptr parser::parse_redirect(parser_node_ptr command, int descriptor) {
	auto mode = redirect_node::file_mode::truncate;

	if (is_literal_type(get_current_token(), literal_token::literal_type::redirect_append)) {
		mode = redirect_node::file_mode::append;
	}

	advance();

	if (is_end()) {
		throw std::runtime_error("unexpected end of stream");
	}

	auto& filename = get_current_token_as<word_token>();
	advance();

	return std::make_unique<redirect_node>(std::move(command),
		filename.get_word(), descriptor, mode);
}

parser_node_ptr parser::parse_run_background(parser_node_ptr command,
	std::pair<int, int> source_span) {
	
	auto node = std::make_unique<run_background_node>(std::move(command), source_span); 
	advance();
	
	return node;
}

parser_node_ptr parser::parse_pipeline(parser_node_ptr initial_command) {
	auto pipeline = std::make_unique<pipeline_node>(std::move(initial_command));

	while (!is_end()
		&& is_literal_type(get_current_token(), literal_token::literal_type::pipe)) {
		
		advance();
		
		auto next_command = parse_command();
		pipeline->add_stage(std::move(next_command));
	}

	return pipeline;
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

std::optional<std::reference_wrapper<const token>> parser::peek() const {
	
	if (token_position + 1 >= tokens.size())
		return std::nullopt;
	
	return std::cref(*tokens[token_position + 1]);
}

void parser::advance() {

	token_position++;

	if (!is_end()
		&& get_current_token().get_type() == whitespace_token::TYPE) {
		
		token_position++;
	}
}

bool parser::is_redirect_type(const token& tok) const {
	return is_literal_type(tok, literal_token::literal_type::redirect_append)
		|| is_literal_type(tok, literal_token::literal_type::redirect_truncate);
}

bool parser::is_literal_type(const token& tok, literal_token::literal_type type) const {
	
	if (tok.get_type() == literal_token::TYPE) {
		auto& literal = static_cast<const literal_token&>(tok);
		return literal.get_literal_type() == type;
	}
	
	return false;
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