#ifndef LITERAL_TOKEN_H_
#define LITERAL_TOKEN_H_

#include "typed_token.h"

class literal_token :
	public typed_token<token::token_type::literal> {
public:
	enum class literal_type {
		redirect_append,
		redirect_truncate,
		run_background,
		pipe
	};

	explicit literal_token(literal_type type) : type(type) {}

	literal_token() = delete;
	~literal_token() = default;

	literal_token(const literal_token& value) = delete;
	literal_token& operator=(const literal_token& value) = delete;

	literal_token(literal_token&& value) = delete;
	literal_token& operator=(literal_token&& value) = delete;

	literal_type get_literal_type() const { return type; }

private:
	literal_type type;
};
#endif