#ifndef LEXER_H_
#define LEXER_H_

#include <vector>
#include <string>
#include <span>
#include <optional>

#include "lexer/special_characters.h"

class lexer {
public:
	enum escape_mode {
		none,
		single_quotes,
		double_quotes
	};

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

	bool at_end() const;
	void skip_whitespace();
	const char current_character() const;
	void reset_state();
	void consume_quotes(std::string& token);
	void consume_double_quotes(std::string& token);
	void consume_characters(std::string& token);
	void consume_escape_sequence(std::string& token, escape_mode mode);
	void escape_one(std::string& token);
	bool is_one_of(const char c, std::span<const char> characters) const;
	std::optional<const char> peek() const;
};

#endif