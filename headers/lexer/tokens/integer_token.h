#ifndef INTEGER_TOKEN_H_
#define INTEGER_TOKEN_H_

#include "typed_token.h"

class integer_token : public typed_token<token::token_type::integer> {
public:
	explicit integer_token(int value) : value(value) {}

	integer_token() = delete;
	~integer_token() = default;

	integer_token(const integer_token& value) = delete;
	integer_token& operator=(const integer_token& value) = delete;

	integer_token(integer_token&& value) = delete;
	integer_token& operator=(integer_token&& value) = delete;

	const int& get_value() const { return value;  }

private:
	const int value;
};

#endif