#include <memory>
#include <utility>
#include <iostream>
#include <ranges>

#include "commands/command_factory.h"
#include "commands/builtins/history_command.h"
#include "commands/command_exceptions.h"
#include "history/history.h"

namespace {
	bool registered = []() -> bool {
		command_factory::instance().add(history_command::NAME, []() -> command_ptr { return std::make_unique<history_command>(); });
		return true;
		}();
}

void history_command::run(const std::vector<std::string>& arguments) {

	if (arguments.size() > 1 && std::ranges::contains(flags::ALL, arguments[1])) {

		if ((arguments.size() > 2 &&
			std::ranges::contains(flags::ALL, arguments[2])) ||
			arguments.size() == 2) {
			throw invalid_arguments(NAME, { "number", "[flags]: rwna", "file_name"});
		}

		auto file_name = arguments[2];

		if (arguments[1] == flags::READ_HISTORY) {
			history::read_history_from_file(file_name);
		}
		else if (arguments[1] == flags::WRITE_HISTORY) {
			history::write_history_to_file(file_name);
		}
		else if (arguments[1] == flags::APPEND_HISTORY) {
			history::append_history_to_file(file_name);
		}
		
		return;
	}
	auto num_entries = arguments.size() > 1 ? std::optional(std::stoi(arguments[1])) : std::nullopt;
	print_history(num_entries);
}

void history_command::print_history(std::optional<int> num_entries) {
	auto history_vector = history::get_history();
	int start_index = num_entries ? history_vector.size() - *num_entries : 0;

	if (start_index < 0)
		start_index = 0;

	for (int i = start_index; i < history_vector.size(); i++) {
		std::cout << i + 1 << " " << history_vector[i] << std::endl;
	}
}