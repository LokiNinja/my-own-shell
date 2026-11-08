#ifndef EXTERNAL_COMMAND_H_
#define EXTERNAL_COMMAND_H_

#include <vector>
#include <string>
#include <optional>

class external_command {
public:
	external_command() = delete;
	~external_command() = default;
	explicit external_command(std::vector<std::string> arguments);

	external_command(const external_command&) = default;
	external_command& operator=(const external_command&) = delete;

	external_command(external_command&&) = default;
	external_command& operator=(external_command&&) = delete;

	void operator()();

private:
	std::vector<std::string> arguments;
	std::optional<std::string> path;
};

#endif