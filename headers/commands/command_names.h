#ifndef COMMAND_NAMES_H_
#define COMMAND_NAMES_H_

#include <string_view>

namespace command_names {
	constexpr std::string_view ECHO = "echo";
	constexpr std::string_view TYPE = "type";
	constexpr std::string_view EXIT = "exit";
	constexpr std::string_view PWD = "pwd";
	constexpr std::string_view CD = "cd";
};

#endif