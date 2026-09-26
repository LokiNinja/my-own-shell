
#include "commands/builtins/complete_command.h"
#include "commands/command_factory.h"

#include <type_traits>

namespace {
	bool registered = []() -> bool {
		command_factory::instance().register_command(complete_command::NAME, []() -> command_ptr { return std::make_unique<complete_command>(); });
		return true;
	}();
};

void complete_command::run(const std::vector<std::string>& arguments) {
}