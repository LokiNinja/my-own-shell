#include <cctype>
#include <algorithm>
#include <vector>

#include "lexer/lexer.h"
#include "lexer/tokens.h"
#include "utilities/enum_utilities.h"
#include "constants.h"

std::vector<token_ptr> lexer::tokenize() {
	std::vector<token_ptr> tokens;

	reset_state();

	while (!at_end()) {
		token_ptr current_token;
		size_t token_start = current_pos;

		if (std::isspace(static_cast<unsigned char>(current_character()))) {
			current_token = consume_whitespace();
		}
		else if (current_character() == constants::GREATER_THAN) {
			current_token = consume_redirect();
		}
		else if (current_character() == constants::AMPERSAND) {
			current_token = consume_run_background();
		}
		else if (current_character() == constants::PIPE) {
			current_token = consume_pipe();
		}
		else {
			current_token = consume_word();
		}

		current_token->set_source_span({ token_start, current_pos });
		tokens.push_back(std::move(current_token));
	}

	return tokens;
}

bool lexer::at_end() const {
	return current_pos >= input.length();
}

bool lexer::is_variable() const {
	auto next_char = peek();
	return current_character() == constants::DOLLAR_SIGN
		&& next_char
		&& (std::isalpha(static_cast<unsigned char>(*next_char))
			|| *next_char == constants::UNDERSCORE);
}

token_ptr lexer::consume_whitespace() {
	int count = 0;
	while (!at_end()
		&& std::isspace(static_cast<unsigned int>(current_character()))) {
		count++;
		current_pos++;
	}

	return std::make_unique<whitespace_token>(count);
}

const char lexer::current_character() const {
	return input[current_pos];
}

void lexer::reset_state() {
	current_pos = 0;
}

token_ptr lexer::consume_word() {
	auto next_word = std::make_unique<word_token>();

	while (!at_end() &&
		!std::isspace(static_cast<unsigned char>(current_character())) &&
		!std::ranges::contains(constants::WORD_DELIMETERS, current_character())) {
		std::string current_segment;

		if (is_variable()) {
			consume_variable(current_segment);
			next_word->add_segment(variable_segment{ current_segment });
			continue;
		}

		if (current_character() == constants::SINGLE_QUOTE) {
			consume_quotes(current_segment);
		}
		else if (current_character() == constants::DOUBLE_QUOTE) {
			consume_double_quotes(current_segment);
		}
		else if (current_character() == constants::BACKSLASH) {
			consume_escape_sequence(current_segment, escape_mode::none);
		}
		else {
			consume_characters(current_segment);
		}

		next_word->add_segment(text_segment{ std::move(current_segment) });
	}
	return next_word;
}

void lexer::consume_quotes(std::string& token_string) {
	current_pos++;

	while (!at_end()
		&& current_character() != constants::SINGLE_QUOTE) {
		
		if (current_character() == constants::BACKSLASH) {
			consume_escape_sequence(token_string, escape_mode::single_quotes);
			continue;
		}

		token_string += current_character();
		current_pos++;
	}

	if (!at_end())
		current_pos++;
}

void lexer::consume_double_quotes(std::string& token_string) {
	current_pos++;
	
	while (!at_end() && current_character() != constants::DOUBLE_QUOTE) {
		if (current_character() == constants::BACKSLASH) {
			consume_escape_sequence(token_string, escape_mode::double_quotes);
			continue;
		}
		
		token_string += current_character();
		current_pos++;
	}
	
	if (!at_end())
		current_pos++;
}

void lexer::consume_variable(std::string& token_string) {
	current_pos++;
	token_string += current_character();
	current_pos++;
	
	while (!at_end()
		&& (isalnum(static_cast<unsigned char>(current_character())) 
			|| current_character() == constants::UNDERSCORE)) {
		token_string += current_character();
		current_pos++;
	}
}

void lexer::consume_characters(std::string& token_string) {
	while (	!at_end() && !std::isspace(static_cast<unsigned char>(current_character())) 
			&& !std::ranges::contains(constants::QUOTES, current_character())
			&& !std::ranges::contains(constants::WORD_DELIMETERS, current_character())
			&& current_character() != constants::DOLLAR_SIGN) {
		if (current_character() == constants::BACKSLASH) {
			consume_escape_sequence(token_string, escape_mode::none);
			continue;
		}
		
		token_string += current_character();
		current_pos++;
	}
}

token_ptr lexer::consume_run_background() {
	current_pos++;
	return std::make_unique<literal_token>(literal_token::literal_type::run_background);
}

token_ptr lexer::consume_pipe() {
	current_pos++;
	return std::make_unique<literal_token>(literal_token::literal_type::pipe);
}

token_ptr lexer::consume_redirect() {
	current_pos++;
	if (current_character() == constants::GREATER_THAN) {
		current_pos++;
		return std::make_unique<literal_token>(literal_token::literal_type::redirect_append);
	}
	return std::make_unique<literal_token>(literal_token::literal_type::redirect_truncate);
}

void lexer::consume_escape_sequence(std::string& token_string, escape_mode mode) {
	
	if (mode == escape_mode::single_quotes) {
		token_string += current_character();
		current_pos++;
		return;
	}
	
	auto next_character = peek();
	if (!next_character.has_value())
		return;

	if (mode == escape_mode::none) {
		escape_one(token_string);
		return;
	}
	
	if (std::ranges::contains(constants::DOUBLE_QUOTE_ESCAPE_SEQUENCES, next_character.value())) {
		escape_one(token_string);
	}
}

void lexer::escape_one(std::string& token_string) {
	current_pos++;
	token_string += current_character();
	current_pos++;
}

std::optional<const char> lexer::peek() const {
	if (current_pos + 1 >= input.size())
		return std::nullopt;
	return input[current_pos + 1];
}