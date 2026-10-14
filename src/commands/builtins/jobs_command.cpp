
#include "commands/command_factory.h"
#include "commands/builtins/jobs_command.h"

namespace {
	bool registered = []() -> bool {
		command_factory::instance().register_command(jobs_command::NAME, []() -> command_ptr { return std::make_unique<jobs_command>(); });
		return true;
	}();
}

void jobs_command::run(const std::vector<std::string>& arguments) {

}