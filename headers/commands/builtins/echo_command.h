#ifndef ECHO_COMMAND_H_
#define ECHO_COMMAND_H_

#include <string_view>

#include "../command.h"
#include "../command_names.h"

class echo_command : public command {

public:
	echo_command() = default;
	virtual ~echo_command() = default;

	echo_command(const echo_command&) = delete;
	echo_command& operator=(const echo_command&) = delete;

	echo_command(echo_command&&) = delete;
	echo_command& operator=(echo_command&&) = delete;

	void run(const std::vector<std::string>& arguments) override;

	constexpr static const std::string_view NAME = command_names::ECHO;
};

#endif