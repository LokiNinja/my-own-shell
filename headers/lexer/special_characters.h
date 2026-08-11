#ifndef SPECIAL_CHARACTERS_H_
#define SPECIAL_CHARACTERS_H_

#include <array>

namespace special_characters {

	constexpr char SINGLE_QUOTE = '\'';
	constexpr char DOUBLE_QUOTE = '\"';
	constexpr char BACKSLASH = '\\';

	constexpr std::array<char, 3> ALL =
	{	special_characters::SINGLE_QUOTE,
		special_characters::DOUBLE_QUOTE,
		special_characters::BACKSLASH };
}


#endif