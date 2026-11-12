
#include "commands/command_factory.h"
#include "commands/builtins/jobs_command.h"
#include "execution/background_registry.h"

namespace {
	bool registered = []() -> bool {
		command_factory::instance().add(jobs_command::NAME, []() -> command_ptr { return std::make_unique<jobs_command>(); });
		return true;
	}();
}

void jobs_command::run(const std::vector<std::string>& arguments) {
	auto& registry = background_registry::instance();
	
	registry.reap();
	registry.print();
}