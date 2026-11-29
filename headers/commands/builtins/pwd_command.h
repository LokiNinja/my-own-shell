#ifndef PWD_COMMAND_H_
#define PWD_COMMAND_H_

#include "commands/typed_command.h"

class pwd_command : public typed_command<"pwd"> {
public:
	pwd_command() = default;
	~pwd_command() = default;

	pwd_command(const pwd_command&) = delete;
	pwd_command& operator=(const pwd_command&) = delete;

	pwd_command(pwd_command&&) = delete;
	pwd_command& operator=(pwd_command&&) = delete;


	void run(const std::vector<std::string> &arguments) override;
};

#endif