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
				consume_escape_sequence(current_token);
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

char lexer::current_character() const {
	return input[current_pos];
}

void lexer::reset_state() {
	current_pos = 0;
	tokens = {};
}

void lexer::consume_quotes(std::string& token) {
	current_pos++;
	while (!at_end() && current_character() != special_characters::SINGLE_QUOTE) {
		token += current_character();
		current_pos++;
	}
	if (!at_end())
		current_pos++;
}

void lexer::consume_double_quotes(std::string& token) {
	current_pos++;
	while (!at_end() && current_character() != special_characters::DOUBLE_QUOTE) {
		token += current_character();
		current_pos++;
	}
	if (!at_end())
		current_pos++;
}

void lexer::consume_characters(std::string& token) {

	while (!at_end() && !std::isspace(static_cast<unsigned char>(current_character())) && !is_special()) {
		token += current_character();
		current_pos++;
	}
}

void lexer::consume_escape_sequence(std::string& token) {
	current_pos++;
	if (!at_end())
		token += current_character();
	current_pos++;
}

bool lexer::is_special() const {
	return std::find(lexer_characters.begin(), lexer_characters.end(), input[current_pos]) != lexer_characters.end();
}