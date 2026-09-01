#include <cctype>
#include <algorithm>
#include <vector>

#include "lexer/lexer.h"
#include "lexer/tokens.h"
#include "lexer/special_characters.h"

//TODO: for debug only, remove
#include <iostream>
void print_tokens(const std::vector<token_ptr>& tokens) {
	for (auto& ptr : tokens) {
		std::cout << ptr->get_type() << " ";
	}
	std::cout << std::endl;
}

std::vector<token_ptr> lexer::tokenize() {
	std::vector<token_ptr> tokens;

	reset_state();

	while (!at_end()) {
		skip_whitespace();

		if (at_end()) {
			break;
		}

		token_ptr current_token;

		if (current_character() == special_characters::STDOUT_REDIRECT) {
			current_token = consume_stdout_redirect();
		}
		else if (current_character() == '1' && peek() == special_characters::STDOUT_REDIRECT) {
			current_pos++;
			current_token = consume_stdout_redirect();
		}
		else {
			current_token = consume_word();
		}

		tokens.push_back(std::move(current_token));
	}

	return tokens;
}

bool lexer::at_end() const {
	return current_pos >= input.length();
}

void lexer::skip_whitespace() {
	while (!at_end() && std::isspace(static_cast<unsigned int>(current_character()))) {
		current_pos++;
	}
}

const char lexer::current_character() const {
	return input[current_pos];
}

void lexer::reset_state() {
	current_pos = 0;
}

token_ptr lexer::consume_word() {
	std::string current_word;

	while (!at_end() &&
		!std::isspace(static_cast<unsigned char>(current_character())) &&
		!is_one_of(current_character(), special_characters::DELIMITERS)) {

		if (current_character() == special_characters::SINGLE_QUOTE) {
			consume_quotes(current_word);
		}
		else if (current_character() == special_characters::DOUBLE_QUOTE) {
			consume_double_quotes(current_word);
		}
		else if (current_character() == special_characters::BACKSLASH) {
			consume_escape_sequence(current_word, escape_mode::none);
		}
		else {
			consume_characters(current_word);
		}
	}
	return std::make_unique<word>(current_word);
}

void lexer::consume_quotes(std::string& token_string) {
	current_pos++;

	while (!at_end() && current_character() != special_characters::SINGLE_QUOTE) {
		
		if (current_character() == special_characters::BACKSLASH) {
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
	
	while (!at_end() && current_character() != special_characters::DOUBLE_QUOTE) {
		
		if (current_character() == special_characters::BACKSLASH) {
			consume_escape_sequence(token_string, escape_mode::double_quotes);
			continue;
		}
		
		token_string += current_character();
		
		current_pos++;
	}
	
	if (!at_end())
		current_pos++;
}

void lexer::consume_characters(std::string& token_string) {
	while (!at_end() && !std::isspace(static_cast<unsigned char>(current_character())) && !is_one_of(current_character(), special_characters::QUOTES)) {
		
		if (current_character() == special_characters::BACKSLASH) {
			consume_escape_sequence(token_string, escape_mode::none);
			continue;
		}
		
		token_string += current_character();
		
		current_pos++;
	}
}

token_ptr lexer::consume_stdout_redirect() {
	current_pos++;
	return std::make_unique<stdout_redirect>();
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
	
	if (is_one_of(next_character.value(), special_characters::DOUBLE_QUOTE_ESCAPE_SEQUENCES)) {
		escape_one(token_string);
	}
	return;
}

void lexer::escape_one(std::string& token_string) {
	current_pos++;
	token_string += current_character();
	current_pos++;
}


bool lexer::is_one_of(const char c, std::span<const char> characters) const {
	return std::find(characters.begin(), characters.end(), c) != characters.end();
}

std::optional<const char> lexer::peek() const {
	if (current_pos + 1 >= input.size())
		return std::nullopt;
	return std::optional(input[current_pos + 1]);
}