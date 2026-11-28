#ifndef REDIRECT_APPEND_TOKEN_H_
#define REDIRECT_APPEND_TOKEN_H_

#include "typed_token.h"

class redirect_append_token : public typed_token<token::token_type::redirect_append> {
public:

	redirect_append_token() = default;
	~redirect_append_token() = default;

	redirect_append_token(const redirect_append_token&) = delete;
	redirect_append_token& operator=(const redirect_append_token&) = delete;

	redirect_append_token(redirect_append_token&&) = delete;
	redirect_append_token& operator=(redirect_append_token&&) = delete;
};

#endif