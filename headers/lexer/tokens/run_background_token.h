#ifndef RUN_BACKGROUND_TOKEN_H_
#define RUN_BACKGROUND_TOKEN_H_

#include "typed_token.h"

class run_background_token : public typed_token<token::token_type::run_background> {
public:

	run_background_token() = default;
	~run_background_token() = default;

	run_background_token(const run_background_token&) = delete;
	run_background_token& operator=(const run_background_token&) = delete;

	run_background_token(run_background_token&&) = delete;
	run_background_token& operator=(run_background_token&&) = delete;
};

#endif