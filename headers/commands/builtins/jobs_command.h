#ifndef JOBS_COMMAND_H_
#define JOBS_COMMAND_H_

#include "commands/typed_command.h"

class jobs_command : public typed_command<"jobs"> {
public:
	jobs_command() = default;
	~jobs_command() = default;

	jobs_command(const jobs_command&) = delete;
	jobs_command& operator=(const jobs_command&) = delete;

	jobs_command(jobs_command&&) = delete;
	jobs_command& operator=(jobs_command&&) = delete;

	void run(const std::vector<std::string>& arguments) override;
};

#endif