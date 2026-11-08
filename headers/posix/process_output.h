#ifndef PROCESS_OUTPUT_H_
#define PROCESS_OUTPUT_H_

#include <string>

#include "posix/file_descriptor.h"
#include "execution/external_command_runner.h"

class process_output {
public:

	process_output() = delete;
	~process_output() noexcept;

	process_output(file_descriptor&& descriptor, int process_id, external_command_runner::wait_mode mode = external_command_runner::wait_mode::wait) noexcept
		: descriptor(std::move(descriptor)), process_id(process_id), mode(mode) {}

	process_output(process_output&& output)  noexcept = default;
	process_output& operator=(process_output&&) = delete;

	process_output(const process_output&) = delete;
	process_output& operator=(const process_output&) = delete;

	void wait();
	std::string read() const;
	int get_process_id() const { return process_id; }

private:
	external_command_runner::wait_mode mode;
	file_descriptor descriptor;
	int process_id;
};

#endif