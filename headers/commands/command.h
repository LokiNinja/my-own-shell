#ifndef COMMAND_H_
#define COMMAND_H_

#include <vector>
#include <string>
#include <string_view>
#include <memory>

class command {
public:

	virtual ~command() = default;

	command(const command&) = delete;
	command& operator=(const command&) = delete;

	command(command&&) = delete;
	command& operator=(command&&) = delete;

	virtual void run(const std::vector<std::string>& arguments) = 0;

	virtual std::string_view get_name() const = 0;

protected:
	command() = default;
};

using command_ptr = std::unique_ptr<command>;

#endif