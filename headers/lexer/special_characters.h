#ifndef SPECIAL_CHARACTERS_H_
#define SPECIAL_CHARACTERS_H_

#include <array>

namespace special_characters {

	constexpr char SINGLE_QUOTE = '\'';
	constexpr char DOUBLE_QUOTE = '\"';
	constexpr char BACKSLASH = '\\';
	constexpr char STDOUT_REDIRECT = '>';

	constexpr std::array<const char, 2> QUOTES = {	
		special_characters::SINGLE_QUOTE,
		special_characters::DOUBLE_QUOTE 
	};

	constexpr std::array<const char, 2> DOUBLE_QUOTE_ESCAPE_SEQUENCES = {
		special_characters::DOUBLE_QUOTE,
		special_characters::BACKSLASH
	};

	constexpr std::array<const char, 1> DELIMITERS = {
		special_characters::STDOUT_REDIRECT
	};
}


#endif