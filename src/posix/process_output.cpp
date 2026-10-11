
#include <sys/wait.h>

#include "posix/process_output.h"


void process_output::wait() {
	descriptor.read();
	::waitpid(process_id, nullptr, 0);
}

std::string process_output::read() const {
	return descriptor.read();
}

process_output::~process_output() {
	wait();
}