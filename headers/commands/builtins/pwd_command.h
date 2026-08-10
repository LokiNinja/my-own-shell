#ifndef PWD_COMMAND_H_
#define PWD_COMMAND_H_

#include <string_view>

#include "../command_names.h"
#include "../command.h"

class pwd_command : public command {
public:
	void run(const std::vector<std::string> &arguments) override;

	constexpr static const std::string_view NAME = command_names::PWD;
};

#endif