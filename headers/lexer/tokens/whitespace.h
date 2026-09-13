#ifndef WHITESPACE_H_
#define WHITESPACE_H_

#include "typed_token.h"

class whitespace : public typed_token<token::token_type::whitespace> {
public:
	explicit whitespace(int count) : count(count) {}

	whitespace() = delete;
	~whitespace() = default;

	whitespace(const whitespace& value) = delete;
	whitespace& operator=(const whitespace& value) = delete;

	whitespace(whitespace&& value) = delete;
	whitespace& operator=(whitespace&& value) = delete;

	const int& get_count() const { return count; }

private:
	const int count;
};

#endif