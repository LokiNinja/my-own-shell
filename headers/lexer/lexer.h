#ifndef LEXER_H_
#define LEXER_H_

#include <string>
#include <span>
#include <optional>
#include <vector>
#include <functional>

#include "tokens/token.h"

using lexer_predicate = std::function<bool(const char)>;

class lexer {
public:
	explicit lexer(std::string& input) : input(input) {}

	lexer() = delete;
	~lexer() = default;

	lexer(const lexer&) = delete;
	lexer& operator=(const lexer&) = delete;

	lexer(lexer&&) = delete;
	lexer& operator=(lexer&&) = delete;

	std::vector<token_ptr> tokenize();

private:
	std::string input;
	size_t current_pos = 0;

	bool at_end() const;
	bool is_expansion() const;
	bool consume_escape_sequence(std::string& token_string, lexer_predicate predicate);
	const char current_character() const;
	std::optional<const char> peek(size_t n = 1) const;
	
	void reset_state();
	void consume_expansion(std::string& token_string);
	void consume_quotes(std::string& token_string);
	void consume_double_quotes(std::string& token_string);
	void consume_characters(std::string& token_string);
	void consume_brackets(std::string& token_string);
	void consume_while(std::string& token_string, lexer_predicate condition, lexer_predicate escape_predicate);
	void escape_one(std::string& token_string);
	
	token_ptr consume_redirect();
	token_ptr consume_run_background();
	token_ptr consume_pipe();
	token_ptr consume_word();
	token_ptr consume_whitespace();
};

#endif