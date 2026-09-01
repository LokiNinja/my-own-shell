#ifndef LEXER_H_
#define LEXER_H_

#include <string>
#include <span>
#include <optional>

#include "tokens/token.h"

class lexer {
public:
	enum escape_mode {
		none,
		single_quotes,
		double_quotes
	};

	lexer() = delete;
	~lexer() = default;

	lexer(const lexer&) = delete;
	lexer& operator=(const lexer&) = delete;

	lexer(lexer&&) = delete;
	lexer& operator=(lexer&&) = delete;

	explicit lexer(std::string&& input) : input(std::move(input)) {}

	std::vector<token_ptr> tokenize();

private:

	std::string input;
	size_t current_pos = 0;

	bool at_end() const;
	void skip_whitespace();
	const char current_character() const;
	void reset_state();
	token_ptr consume_word();
	void consume_quotes(std::string& token_string);
	void consume_double_quotes(std::string& token_string);
	void consume_characters(std::string& token_string);
	token_ptr consume_stdout_redirect();
	void consume_escape_sequence(std::string& token_string, escape_mode mode);
	void escape_one(std::string& token_string);
	bool is_one_of(const char c, std::span<const char> characters) const;
	std::optional<const char> peek() const;
};

#endif