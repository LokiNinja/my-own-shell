#ifndef EXTERNAL_COMMAND_RUNNER_H_
#define EXTERNAL_COMMAND_RUNNER_H_

#include <sys/wait.h>
#include <unistd.h>
#include <vector>
#include <algorithm>

#include "utilities/string_utilities.h"
#include "utilities/file_utilities.h"
#include "commands/command_exceptions.h"

namespace external_command_runner {

	void try_run(std::vector<std::string> &arguments) {

		auto path = file_utilities::find_first_in_path(file_utilities::named_executable(arguments[0]));

		if (!path.has_value())
			throw command_not_found(arguments[0]);

		std::vector<char*> converted_arguments;

		converted_arguments.resize(arguments.size() + 1);

		std::transform(arguments.begin(), arguments.end(), converted_arguments.begin(), [](std::string& argument) -> char* {
			return argument.data();
		});
		
		pid_t pid = fork();

		if (pid == -1) {
			throw command_error("failed to launch child process");
		} 
		else if (pid == 0) {
			execv(path.value().c_str(), converted_arguments.data());

			std::perror("execv");
			_exit(1);
		}

		waitpid(pid, nullptr, 0);
	}
}

#endif