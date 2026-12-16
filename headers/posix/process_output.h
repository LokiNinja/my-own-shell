#ifndef PROCESS_OUTPUT_H_
#define PROCESS_OUTPUT_H_

#include <string>
#include <utility>
#include <sys/types.h>

#include "posix/file_descriptor.h"

class process_output {
public:
	enum class wait_mode {
		wait,
		no_wait
	};

	process_output(file_descriptor&& descriptor, pid_t process_id,
		wait_mode mode = wait_mode::wait) noexcept :
		descriptor(std::move(descriptor)),
		process_id(process_id),
		mode(mode) {}

	process_output() = delete;
	~process_output() noexcept ;

	process_output(process_output&& other) noexcept :
		mode(other.mode),
		descriptor(std::move(other.descriptor)),
		process_id(std::exchange(other.process_id, -1)) {}

	process_output& operator=(process_output&&) = delete;

	process_output(const process_output&) = delete;
	process_output& operator=(const process_output&) = delete;

	std::string read() const;
	pid_t get_process_id() const { return process_id; }

private:
	wait_mode mode;
	file_descriptor descriptor;
	pid_t process_id;

	void wait();
};

#endif