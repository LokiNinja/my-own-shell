#ifndef RUN_BACKGROUND_H_
#define RUN_BACKGROUND_H_

#include "typed_token.h"

class run_background : public typed_token<token::token_type::run_background> {
public:

	run_background() = default;
	~run_background() = default;

	run_background(const run_background&) = delete;
	run_background& operator=(const run_background&) = delete;

	run_background(run_background&&) = delete;
	run_background& operator=(run_background&&) = delete;
};

#endif