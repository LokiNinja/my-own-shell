#ifndef SPECIAL_TOKENS_H_
#define SPECIAL_TOKENS_H_

#include <array>

#include "lexer/tokens.h"

namespace special_tokens {

	constexpr std::array<token::token_type, 1> COMMAND_LIST_DELIMETERS = {
		run_background::TYPE
	};
}

#endif