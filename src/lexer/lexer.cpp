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

bool lexer::is_expansion() const {
	auto next_char = peek();

	return !at_end()
		&& current_character() == constants::DOLLAR_SIGN
		&& next_char
		&& (std::isalnum(static_cast<unsigned char>(*next_char))
			|| *next_char == constants::UNDERSCORE
			|| *next_char == constants::OPEN_BRACKET);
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

	while (!at_end() 
		&& !std::isspace(static_cast<unsigned char>(current_character())) 
		&& !std::ranges::contains(constants::NODE_LITERALS, current_character())) {
		
		std::string current_segment;

		if (is_expansion()) {
			consume_expansion(current_segment);
			next_word->add_segment(variable_segment{ std::move(current_segment) });
			continue;
		}

		if (current_character() == constants::SINGLE_QUOTE) {
			consume_quotes(current_segment);
		}
		else if (current_character() == constants::DOUBLE_QUOTE) {
			consume_double_quotes(current_segment);
		}
		else if (current_character() == constants::BACKSLASH) {
			if (!consume_escape_sequence(current_segment,
				[](const char c) {
					return true;
				})) {
				current_segment += current_character();
				current_pos++;
			}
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

	consume_while(token_string,
		[](const char c) {
			return c != constants::SINGLE_QUOTE;
		}, [](const char c) {
			return false;
		});

	if (at_end()) {
		throw std::runtime_error("illegal expression");
	}
	
	current_pos++;
}

void lexer::consume_double_quotes(std::string& token_string) {
	current_pos++;
	
	consume_while(token_string,
		[](const char c) {
			return c != constants::DOUBLE_QUOTE;
		}, [](const char c) {
			return std::ranges::contains(constants::DOUBLE_QUOTE_ESCAPE_SEQUENCES, c);
		});

	if (at_end()) {
		throw std::runtime_error("illegal expression");
	}

	current_pos++;
}

void lexer::consume_expansion(std::string& token_string) {
	current_pos++;
	
	if (current_character() == constants::OPEN_BRACKET) {
		current_pos++;
		consume_brackets(token_string);
	}
	else {
		consume_characters(token_string);
	}

	if (token_string.size() == 0) {
		throw std::runtime_error("invalid expansion");
	}
}

void lexer::consume_brackets(std::string& token_string) {
	int depth = 1;

	while (!at_end() && depth != 0) {
		if (current_character() == constants::CLOSE_BRACKET) {
			depth--;
		}
		else if (current_character() == constants::OPEN_BRACKET) {
			depth++;
		}
		else {
			token_string += current_character();
		}
		current_pos++;
	}

	if (depth != 0) {
		throw std::runtime_error("illegal expansion");
	}
}

void lexer::consume_while(std::string& token_string, lexer_predicate condition, lexer_predicate escape_predicate) {

	while (!at_end() && condition(current_character())) {
		
		if (current_character() == constants::BACKSLASH
				&& consume_escape_sequence(token_string, escape_predicate)) {
			continue;
		}

		token_string += current_character();
		current_pos++;
	}
}

void lexer::consume_characters(std::string& token_string) {
	consume_while(token_string, [this](const char c) {
		return !std::isspace(static_cast<unsigned char>(c))
			&& !std::ranges::contains(constants::QUOTES, c)
			&& !std::ranges::contains(constants::NODE_LITERALS, c)
			&& !is_expansion();
	}, [] (const char c) {
		return true;
	});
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

bool lexer::consume_escape_sequence(std::string& token_string, lexer_predicate predicate) {
	
	auto next_char = peek();
	
	if (!next_char)
		return false;

	if (predicate(*next_char)) {
		escape_one(token_string);
		return true;
	}
	return false;
}

void lexer::escape_one(std::string& token_string) {
	current_pos++;
	token_string += current_character();
	current_pos++;
}

std::optional<const char> lexer::peek(size_t n) const {
	if (current_pos + n >= input.size())
		return std::nullopt;
	return input[current_pos + n];
}