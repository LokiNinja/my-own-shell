#ifndef HISTORY_COMMAND_H_
#define HISTORY_COMMAND_H_

#include <optional>
#include <array>
#include <string_view>

#include "commands/typed_command.h"

class history_command : public typed_command<"history"> {
public:
	history_command() = default;
	~history_command() = default;

	history_command(const history_command&) = delete;
	history_command& operator=(const history_command&) = delete;

	history_command(history_command&&) = delete;
	history_command& operator=(history_command&&) = delete;

	void run(const std::vector<std::string>& arguments) override;

private:
	struct flags {
		static constexpr std::string_view READ_FILE = "-r";
		static constexpr std::array<std::string_view, 1> ALL = { READ_FILE };
	};

	void print_history(std::optional<int> num_entries);
};

#endif