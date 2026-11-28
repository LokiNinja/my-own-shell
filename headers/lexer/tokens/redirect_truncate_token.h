#ifndef REDIRECT_TOKEN_H_
#define REDIRECT_TOKEN_H_

#include "typed_token.h"

class redirect_truncate_token : public typed_token<token::token_type::redirect_truncate> {
public:

	redirect_truncate_token() = default;
	~redirect_truncate_token() = default;

	redirect_truncate_token(const redirect_truncate_token&) = delete;
	redirect_truncate_token& operator=(const redirect_truncate_token&) = delete;

	redirect_truncate_token(redirect_truncate_token&&) = delete;
	redirect_truncate_token& operator=(redirect_truncate_token&&) = delete;
};

#endif