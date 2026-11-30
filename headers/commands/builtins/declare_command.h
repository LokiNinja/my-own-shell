#ifndef DECLARE_COMMAND_H_
#define DECLARE_COMMAND_H_

#include "commands/typed_command.h"

class declare_command : public typed_command<"declare"> {
public:
	declare_command() = default;
	~declare_command() = default;

	declare_command(const declare_command&) = delete;
	declare_command& operator=(const declare_command&) = delete;

	declare_command(declare_command&&) = delete;
	declare_command& operator=(declare_command&&) = delete;

	void run(const std::vector<std::string>& arguments) override;
};

#endif