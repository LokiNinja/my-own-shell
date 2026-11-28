
#include <stdexcept>
#include <optional>
#include <memory>
#include <algorithm>
#include <utility>

#include "parser/parser.h"
#include "parser/parser_nodes.h"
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

		if (!is_end() && get_current_token().get_type() == pipe_token::TYPE) {
			next_command = parse_pipeline(std::move(next_command));
		}
		else if (!is_end() && get_current_token().get_type() == run_background_token::TYPE) {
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

	while (!is_end() && !std::ranges::contains(constants::COMMAND_LIST_DELIMETERS,
		get_current_token().get_type())) {

		if (get_current_token().get_type() == integer_token::TYPE) {

			const integer_token& integer = get_current_token_as<integer_token>();

			if (auto next_token = peek(); next_token && is_redirect_type(next_token.value().get())) {
				advance();
				root = parse_redirect(std::move(root), integer.get_value());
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
			throw std::runtime_error("unexpected token");
		}
	}

	return root;
}

parser_node_ptr parser::parse_command_name() {
	auto& command_name = get_current_token_as<word_token>();
	auto root = std::make_unique<command_node>(command_name.get_value());
	advance();	
	return root;
}

void parser::parse_argument(command_node& command) {

	if (get_current_token().get_type() == word_token::TYPE) {
		auto& token = get_current_token_as<word_token>();
		command.add_argument(token.get_value());
	}
	else if (get_current_token().get_type() == integer_token::TYPE) {
		auto& token = get_current_token_as<integer_token>();
		command.add_argument(std::to_string(token.get_value()));
	}
	else {
		throw std::runtime_error("unexpected token");
	}

	advance();
}


parser_node_ptr parser::parse_redirect(parser_node_ptr command, int descriptor) {
	auto mode = redirect_node::file_mode::truncate;

	if (get_current_token().get_type() == redirect_append_token::TYPE) {
		mode = redirect_node::file_mode::append;
	}

	advance();

	if (is_end()) {
		throw std::runtime_error("unexpected end of stream");
	}

	auto& filename = get_current_token_as<word_token>();
	advance();

	return std::make_unique<redirect_node>(std::move(command),
		filename.get_value(), descriptor, mode);
}

parser_node_ptr parser::parse_run_background(parser_node_ptr command,
	std::pair<int, int> source_span) {
	
	auto node = std::make_unique<run_background_node>(std::move(command), source_span); 
	advance();
	return node;
}

parser_node_ptr parser::parse_pipeline(parser_node_ptr initial_command) {
	auto pipeline = std::make_unique<pipeline_node>(std::move(initial_command));

	while (!is_end() && get_current_token().get_type() == pipe_token::TYPE) {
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

	if (!is_end() && get_current_token().get_type() == whitespace_token::TYPE) {
		token_position++;
	}
}

bool parser::is_redirect_type(const token& next_token) const {
	return next_token.get_type() == redirect_truncate_token::TYPE ||
		next_token.get_type() == redirect_append_token::TYPE;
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