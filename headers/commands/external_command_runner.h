#ifndef EXTERNAL_COMMAND_RUNNER_H_
#define EXTERNAL_COMMAND_RUNNER_H_

#include <sys/wait.h>
#include <unistd.h>
#include <vector>
#include <algorithm>
#include <optional>

#include "utilities/string_utilities.h"
#include "utilities/file_utilities.h"
#include "commands/command_exceptions.h"
#include "posix/process_output.h"
#include "posix/descriptor_redirect.h"

namespace {
	enum output_mode {
		no_capture,
		capture
	};

	inline process_output try_run_internal(std::vector<std::string>& arguments, output_mode mode = output_mode::no_capture) {
		std::optional<std::string> path;

		if (arguments[0].find('/') != std::string::npos)
			path = arguments[0];
		else
			path = file_utilities::find_first_in_path(file_utilities::named_executable(arguments[0]));

		if (!path)
			throw command_not_found(arguments[0]);

		std::vector<char*> converted_arguments;

		converted_arguments.resize(arguments.size() + 1);

		std::transform(arguments.begin(), arguments.end(), converted_arguments.begin(), [](std::string& argument) -> char* {
			return argument.data();
		});

		int read_write[2];

		if (::pipe(read_write) != 0) {
			throw command_failed_error(arguments[0]);
		}

		file_descriptor read(-1);
		file_descriptor write(-1);

		pid_t pid = ::fork();

		if (pid == -1) {
			::close(read_write[0]);
			::close(read_write[1]);
			throw command_failed_error(arguments[0]);
		}
		else if (pid == 0) {

			::close(read_write[0]);

			std::optional<descriptor_redirect> redirect;

			if (mode == output_mode::capture) {
				write = file_descriptor(read_write[1]);
				redirect.emplace(1, write);
			}
			else {
				::close(read_write[1]);
			}

			::execv(path.value().c_str(), converted_arguments.data());

			std::perror("execv");
			_exit(1);
		}

		::close(read_write[1]);

		if (mode == output_mode::capture) {
			read = file_descriptor(read_write[0]);
		}
		else {
			::close(read_write[0]);
		}

		return process_output(std::move(read), pid);
	}
}

namespace external_command_runner {

	inline void try_run(std::vector<std::string>& arguments) {
		try_run_internal(arguments, output_mode::no_capture);
	}

	inline process_output try_run_output(std::vector<std::string>& arguments) {
		return try_run_internal(arguments, output_mode::capture);
	}
}

#endif