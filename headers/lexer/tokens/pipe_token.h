#ifndef PIPE_TOKEN_H_
#define PIPE_TOKEN_H_


#include "typed_token.h"

class pipe_token : public typed_token<token::token_type::pipe> {
public:

	pipe_token() = default;
	~pipe_token() = default;

	pipe_token(const pipe_token&) = delete;
	pipe_token& operator=(const pipe_token&) = delete;

	pipe_token(pipe_token&&) = delete;
	pipe_token& operator=(pipe_token&&) = delete;
};

#endif