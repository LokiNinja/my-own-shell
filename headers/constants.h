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
	constexpr char DOLLAR_SIGN = '$';
	constexpr char UNDERSCORE = '_';
	constexpr char OPEN_BRACKET = '{';
	constexpr char CLOSE_BRACKET = '}';

	constexpr std::array QUOTES {	
		SINGLE_QUOTE,
		DOUBLE_QUOTE
	};

	constexpr std::array DOUBLE_QUOTE_ESCAPE_SEQUENCES {
		DOUBLE_QUOTE,
		BACKSLASH
	};

	constexpr std::array NODE_LITERALS {
		GREATER_THAN,
		AMPERSAND,
		PIPE
	};

	constexpr std::array EXPANSION_LITERALS {
		OPEN_BRACKET,
		CLOSE_BRACKET,
		DOLLAR_SIGN
	};

	constexpr std::array COMMAND_LIST_DELIMETERS{
		literal_token::literal_type::run_background,
		literal_token::literal_type::pipe
	};
}


#endif