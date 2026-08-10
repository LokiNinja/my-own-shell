#ifndef CD_COMMAND_H_
#define CD_COMMAND_H_

#include <string_view>
#include <string>

#include "../command_names.h"
#include "../command.h"

class cd_command : public command {
public:

	void run(const std::vector<std::string>& arguments) override;

	constexpr static const std::string_view NAME = command_names::CD;
};

#endif