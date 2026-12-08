#ifndef DECLARE_COMMAND_H_
#define DECLARE_COMMAND_H_

#include <string_view>
#include <array>

#include "commands/typed_command.h"

class declare_command : public typed_command<"declare"> {
public:
	declare_command() = default;
	~declare_command() = default;

	declare_command(const declare_command&) = delete;
	declare_command& operator=(const declare_command&) = delete;

	declare_command(declare_command&&) = delete;
	declare_command& operator=(declare_command&&) = delete;

	void run(const std::vector<std::string>& arguments) override;

private:
	struct flags {
		static constexpr std::string_view PRINT = "-p";
		static constexpr std::array ALL { PRINT };
	};

	void print_variable(size_t& pos, const std::vector<std::string>& arguments) const;
	void declare_variable(size_t& arg_pos, const std::vector<std::string>& arguments) const;
};

#endif