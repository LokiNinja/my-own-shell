#ifndef PROCESS_OUTPUT_H_
#define PROCESS_OUTPUT_H_

#include <string>

#include "posix/file_descriptor.h"

class process_output {
public:

	process_output() = delete;
	~process_output() noexcept;

	process_output(file_descriptor&& descriptor, int process_id) noexcept : descriptor(std::move(descriptor)), process_id(process_id) {}

	process_output(process_output&& output)  noexcept : descriptor(std::move(output.descriptor)), process_id(output.process_id) {}
	process_output& operator=(process_output&&) = delete;

	process_output(const process_output&) = delete;
	process_output& operator=(const process_output&) = delete;

	void wait();
	std::string read() const;

private:
	file_descriptor descriptor;
	int process_id;
};

#endif