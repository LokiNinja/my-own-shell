#include <memory>
#include <ranges>
#include <utility>
#include <iostream>

#include "commands/command_factory.h"
#include "commands/builtins/history_command.h"
#include "history/history.h"

namespace {
	bool registered = []() -> bool {
		command_factory::instance().add(history_command::NAME, []() -> command_ptr { return std::make_unique<history_command>(); });
		return true;
		}();
}

void history_command::run(const std::vector<std::string>& arguments) {

	auto history_vector = history::get_history();

	for (auto [index, line] : std::views::enumerate(std::as_const(history_vector))) {
		std::cout << index + 1 << " " << line << std::endl;
	}
}