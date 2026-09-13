#ifndef REDIRECT_APPEND_H_
#define REDIRECT_APPEND_H_

#include "typed_token.h"

class redirect_append : public typed_token<token::token_type::redirect_append> {
public:

	redirect_append() = default;
	~redirect_append() = default;

	redirect_append(const redirect_append&) = delete;
	redirect_append& operator=(const redirect_append&) = delete;

	redirect_append(redirect_append&&) = delete;
	redirect_append& operator=(redirect_append&&) = delete;
};

#endif