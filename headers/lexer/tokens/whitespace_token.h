#ifndef WHITESPACE_TOKEN_H_
#define WHITESPACE_TOKEN_H_

#include "typed_token.h"

#ifdef whitespace_token
#undef whitespace_token
#endif

class whitespace_token :
	public typed_token<token::token_type::whitespace> {
public:
	explicit whitespace_token(int count) : count(count) {}

	whitespace_token() = delete;
	~whitespace_token() = default;

	whitespace_token(const whitespace_token& value) = delete;
	whitespace_token& operator=(const whitespace_token& value) = delete;

	whitespace_token(whitespace_token&& value) = delete;
	whitespace_token& operator=(whitespace_token&& value) = delete;

	const int get_count() const { return count; }

private:
	const int count;
};

#endif