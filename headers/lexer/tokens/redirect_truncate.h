#ifndef REDIRECT_H_
#define REDIRECT_H_

#include "typed_token.h"

class redirect_truncate : public typed_token<token::token_type::redirect_truncate> {
public:

	redirect_truncate() = default;
	~redirect_truncate() = default;

	redirect_truncate(const redirect_truncate&) = delete;
	redirect_truncate& operator=(const redirect_truncate&) = delete;

	redirect_truncate(redirect_truncate&&) = delete;
	redirect_truncate& operator=(redirect_truncate&&) = delete;
};

#endif