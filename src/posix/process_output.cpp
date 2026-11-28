
#include <sys/wait.h>

#include "posix/process_output.h"
#include "posix/posix_utilities.h"
#include "execution/external_command_runner.h"

void process_output::wait() {
    if (mode == wait_mode::no_wait || process_id == -1) {
        return;
    }

    descriptor.read();
    posix_utilities::wait_for_process(process_id);
    process_id = -1;
}

std::string process_output::read() const {
	return descriptor.read();
}

process_output::~process_output() {
	wait();
}