#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <array>
#include "lexer/tokens.h"

namespace constants {

	constexpr char SINGLE_QUOTE = '\'';
	constexpr char DOUBLE_QUOTE = '\"';
	constexpr char BACKSLASH = '\\';
	constexpr char GREATER_THAN = '>';
	constexpr char AMPERSAND = '&';
	constexpr char PIPE = '|';

	constexpr std::array<const char, 2> QUOTES = {	
		SINGLE_QUOTE,
		DOUBLE_QUOTE
	};

	constexpr std::array<const char, 2> DOUBLE_QUOTE_ESCAPE_SEQUENCES = {
		DOUBLE_QUOTE,
		BACKSLASH
	};

	constexpr std::array<const char, 3> WORD_DELIMETERS = {
		GREATER_THAN,
		AMPERSAND,
		PIPE
	};

	constexpr std::array<token::token_type, 2> COMMAND_LIST_DELIMETERS = {
		run_background_token::TYPE,
		pipe_token::TYPE
	};
}


#endif