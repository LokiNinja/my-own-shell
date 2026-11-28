#ifndef WORD_TOKEN_H_
#define WORD_TOKEN_H_

#include <string>

#include "typed_token.h"

class word_token : public typed_token<token::token_type::word> {
public:
	explicit word_token(const std::string& value) : value(value) {};
	
	word_token() = delete;
	~word_token() = default;

	word_token(const word_token&) = delete;
	word_token& operator=(const word_token&) = delete;

	word_token(word_token&&) = delete;
	word_token& operator=(word_token&&) = delete;

	const std::string& get_value() const { return value;  };

private:
	std::string value;
};

#endif