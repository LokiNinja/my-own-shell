#ifndef STDOUT_REDIRECT_H_
#define STDOUT_REDIRECT_H_

#include "typed_token.h"

class stdout_redirect : public typed_token<token::token_type::stdout_redirect> {
public:

	stdout_redirect() = default;
	~stdout_redirect() = default;

	stdout_redirect(const stdout_redirect&) = delete;
	stdout_redirect& operator=(const stdout_redirect&) = delete;

	stdout_redirect(stdout_redirect&&) = delete;
	stdout_redirect& operator=(stdout_redirect&&) = delete;
};

#endif