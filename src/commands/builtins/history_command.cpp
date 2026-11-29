#include <memory>

#include "commands/command_factory.h"
#include "commands/builtins/history_command.h"

namespace {
	bool registered = []() -> bool {
		command_factory::instance().add(history_command::NAME, []() -> command_ptr { return std::make_unique<history_command>(); });
		return true;
		}();
}

void history_command::run(const std::vector<std::string>& arguments) {

}