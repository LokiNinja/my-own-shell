#ifndef LEXER_H_
#define LEXER_H_

#include <vector>
#include <string>
#include <array>

#include "lexer/special_characters.h"

class lexer {
public:
	lexer() = delete;
	virtual ~lexer() = default;

	lexer(const lexer&) = delete;
	lexer& operator=(const lexer&) = delete;

	lexer(lexer&&) = delete;
	lexer& operator=(lexer&&) = delete;

	lexer(const std::string& input) : input(input) {}

	std::vector<std::string> tokenize();

private:

	std::vector<std::string> tokens;
	std::string input;
	size_t current_pos = 0;
	inline static constexpr std::array<char, 3> lexer_characters = 
		{	special_characters::SINGLE_QUOTE,
			special_characters::DOUBLE_QUOTE,
			special_characters::BACKSLASH };

	bool at_end() const;
	void skip_whitespace();
	char current_character() const;
	void reset_state();
	void consume_quotes(std::string&);
	void consume_double_quotes(std::string&);
	void consume_characters(std::string&);
	void consume_escape_sequence(std::string&);
	bool is_special() const;
};

#endif