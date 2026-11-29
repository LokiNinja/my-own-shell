#ifndef COMPLETE_COMMAND_H_
#define COMPLETE_COMMAND_H_

#include <array>
#include <string_view>

#include "commands/typed_command.h"

class complete_command : public typed_command<"complete"> {
public:
	complete_command() = default;
	~complete_command() = default;

	complete_command(const complete_command&) = delete;
	complete_command& operator=(const complete_command&) = delete;

	complete_command(complete_command&&) = delete;
	complete_command& operator=(complete_command&&) = delete;

	void run(const std::vector<std::string>& arguments) override;

private:
	struct flags {
		static constexpr std::string_view PRINT = "-p";
		static constexpr std::string_view COMPLETE = "-C";
		static constexpr std::string_view REMOVE = "-r";
		static constexpr std::array<std::string_view, 3> ALL = { PRINT, COMPLETE, REMOVE };
	};

	void print(size_t arg_pos, const std::vector<std::string>& arguments) const;
	void add_completion(size_t arg_pos, const std::vector<std::string>& arguments) const;
	void remove_completion(size_t arg_pos, const std::vector<std::string>& arguments) const;
};

#endif