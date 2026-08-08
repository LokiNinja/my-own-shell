#ifndef COMMAND_NAMES_H_
#define COMMAND_NAMES_H_

#include <string_view>

class command_names {
public:
	inline static std::string_view ECHO = "echo";
	inline static std::string_view TYPE = "type";
	inline static std::string_view EXIT = "exit";
	inline static std::string_view PWD = "pwd";
	inline static std::string_view CD = "cd";
};

#endif