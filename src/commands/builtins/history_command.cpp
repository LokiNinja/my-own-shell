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
	int start_index = arguments.size() > 1 ? history_vector.size() - std::stoi(arguments[1]): 0;

	if (start_index < 0)
		start_index = 0;

	for (int i = start_index; i < history_vector.size(); i++) {
		std::cout << i + 1 << " " << history_vector[i] << std::endl;
	}
}