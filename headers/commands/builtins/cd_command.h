#ifndef CD_COMMAND_H_
#define CD_COMMAND_H_

#include <string>

#include "commands/typed_command.h"

class cd_command : public typed_command<"cd"> {
public:

	cd_command() = default;
	~cd_command() = default;

	cd_command& operator=(const cd_command&) = delete;
	cd_command(const cd_command&) = delete;

	cd_command(cd_command&&) = delete;
	cd_command& operator=(cd_command&&) = delete;

	void run(const std::vector<std::string>& arguments) override;
};

#endif