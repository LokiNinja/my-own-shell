#include <cctype>
#include <algorithm>

#include "lexer/lexer.h"
#include "utilities/string_utilities.h"


std::vector<std::string> lexer::tokenize() {

	reset_state();

	while (!at_end()) {
		skip_whitespace();

		if (at_end())
			break;

		std::string current_token;

		while (!at_end() && !std::isspace(static_cast<unsigned int>(current_character()))) {

			if (current_character() == special_characters::SINGLE_QUOTE) {
				consume_quotes(current_token);
			}
			else if (current_character() == special_characters::DOUBLE_QUOTE) {
				consume_double_quotes(current_token);
			}
			else if (current_character() == special_characters::BACKSLASH) {
				consume_escape_sequence(current_token, escape_mode::none);
			}
			else {
				consume_characters(current_token);
			}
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
	tokens = {};
}

void lexer::consume_quotes(std::string& token) {
	current_pos++;
	while (!at_end() && current_character() != special_characters::SINGLE_QUOTE) {
		if (current_character() == special_characters::BACKSLASH) {
			consume_escape_sequence(token, escape_mode::single_quotes);
				continue;
		}
		token += current_character();
		current_pos++;
	}
	if (!at_end())
		current_pos++;
}

void lexer::consume_double_quotes(std::string& token) {
	current_pos++;
	while (!at_end() && current_character() != special_characters::DOUBLE_QUOTE) {
		if (current_character() == special_characters::BACKSLASH) {
			consume_escape_sequence(token, escape_mode::double_quotes);
				continue;
		}
		token += current_character();
		current_pos++;
	}
	if (!at_end())
		current_pos++;
}

void lexer::consume_characters(std::string& token) {

	while (!at_end() && !std::isspace(static_cast<unsigned char>(current_character())) && !is_one_of(current_character(), special_characters::ALL)) {
		token += current_character();
		current_pos++;
	}
}


void lexer::consume_escape_sequence(std::string& token, escape_mode mode) {
	static std::array<const char, 2> double_quote_escape_characters = {
		special_characters::DOUBLE_QUOTE,
		special_characters::BACKSLASH
	};
	
	if (mode == escape_mode::single_quotes) {
		token += current_character();
		current_pos++;
		return;
	}
	
	auto next_character = peek();
	if (!next_character.has_value())
		return;

	if (mode == escape_mode::none) {
		escape_one(token);
		return;
	}
	
	if (is_one_of(next_character.value(), double_quote_escape_characters)) {
		escape_one(token);
	}
	return;
}

void lexer::escape_one(std::string& token) {
	current_pos++;
	token += current_character();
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