#ifndef COMPLETE_COMMAND_H_
#define COMPLETE_COMMAND_H_

#include "../typed_command.h"

class complete_command : public typed_command<"complete"> {
public:
	complete_command() = default;
	~complete_command() = default;

	complete_command(const complete_command&) = delete;
	complete_command& operator=(const complete_command&) = delete;

	complete_command(complete_command&&) = delete;
	complete_command& operator=(complete_command&&) = delete;

	void run(const std::vector<std::string>& arguments) override;

private:

	void print(const std::string& completion_name) const;
};

#endif