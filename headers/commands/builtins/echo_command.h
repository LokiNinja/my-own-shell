#ifndef ECHO_COMMAND_H_
#define ECHO_COMMAND_H_

#include "commands/typed_command.h"

class echo_command : public typed_command<"echo"> {
public:
	echo_command() = default;
	~echo_command() = default;

	echo_command(const echo_command&) = delete;
	echo_command& operator=(const echo_command&) = delete;

	echo_command(echo_command&&) = delete;
	echo_command& operator=(echo_command&&) = delete;

	void run(const std::vector<std::string>& arguments) override;
};

#endif