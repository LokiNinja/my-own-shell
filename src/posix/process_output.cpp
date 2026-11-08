
#include <sys/wait.h>

#include "posix/process_output.h"
#include "execution/external_command_runner.h"


void process_output::wait() {
	if (mode == external_command_runner::wait_mode::no_wait) {
		return;
	}
	descriptor.read();
	::waitpid(process_id, nullptr, 0);
}

std::string process_output::read() const {
	return descriptor.read();
}

process_output::~process_output() {
	wait();
}