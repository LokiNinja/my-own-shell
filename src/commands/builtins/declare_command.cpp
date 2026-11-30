#include <memory>

#include "commands/builtins/declare_command.h"
#include "commands/command_factory.h"

namespace {
	bool registered = []() -> bool {
		command_factory::instance().add(declare_command::NAME, []() -> command_ptr { return std::make_unique<declare_command>(); });
		return true;
	}();
}

void declare_command::run(const std::vector<std::string>& arguments) {

}