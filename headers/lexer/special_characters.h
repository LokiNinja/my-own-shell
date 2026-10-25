#ifndef SPECIAL_CHARACTERS_H_
#define SPECIAL_CHARACTERS_H_

#include <array>

namespace special_characters {

	constexpr char SINGLE_QUOTE = '\'';
	constexpr char DOUBLE_QUOTE = '\"';
	constexpr char BACKSLASH = '\\';
	constexpr char GREATER_THAN = '>';
	constexpr char AMPERSAND = '&';

	constexpr std::array<const char, 2> QUOTES = {	
		special_characters::SINGLE_QUOTE,
		special_characters::DOUBLE_QUOTE 
	};

	constexpr std::array<const char, 2> DOUBLE_QUOTE_ESCAPE_SEQUENCES = {
		special_characters::DOUBLE_QUOTE,
		special_characters::BACKSLASH
	};

	constexpr std::array<const char, 2> DELIMITERS = {
		special_characters::GREATER_THAN,
		special_characters::AMPERSAND
	};
}


#endif