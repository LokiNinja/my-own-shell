#ifndef TYPE_COMMAND_H_
#define TYPE_COMMAND_H_

#include "commands/typed_command.h"

class type_command : public typed_command<"type"> {
public:
	type_command() = default;
	~type_command() = default;

	type_command(const type_command&) = delete;
	type_command& operator=(const type_command&) = delete;

	type_command(type_command&&) = delete;
	type_command& operator=(type_command&&) = delete;


	void run(const std::vector<std::string>& arguments) override;

private:
	bool check_builtins(const std::string& arg) const;
};

#endif