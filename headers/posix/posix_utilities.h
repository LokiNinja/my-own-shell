#ifndef POSIX_UTILITIES_H_
#define POSIX_UTILITIES_H_

#include <unistd.h>
#include <sys/wait.h>
#include <cstdio>
#include <utility>
#include <iostream>
#include <system_error>
#include <optional>

#include "execution/external_command_runner.h"

namespace posix_utilities {

    inline void exit_on_failure(int result, const char* operation) {
        if (result == -1) {
            std::perror(operation);
            _exit(1);
        }
    }

    inline std::pair<file_descriptor, file_descriptor> create_pipe() {
		int read_write[2];

		if (::pipe(read_write) != 0) {
			throw std::system_error(
				errno,
				std::generic_category(),
				"pipe"
			);
		}

		return {
			file_descriptor(read_write[0]),
			file_descriptor(read_write[1])
		};
    }

	inline pid_t fork_process() {
		std::cout.flush();
		std::cerr.flush();

		pid_t pid = ::fork();

		if (pid == -1) {
			throw std::system_error(
				errno,
				std::generic_category(),
				"fork"
			);
		}

		return pid;
	}

	inline std::optional<std::string> get_env_var(const std::string& env) {
		const char* env_raw = ::getenv(env.c_str());

		if (!env_raw) {
			return std::nullopt;
		}

		return env_raw;
	}

	inline void set_env_variables(const environment_variables& env) {
		for (auto [key, value] : env) {
			exit_on_failure(::setenv(key.c_str(), value.c_str(), 1), "setenv");
		}
	}

	inline int wait_for_process(pid_t pid) {
		int status;

		while (::waitpid(pid, &status, 0) == -1) {
			if (errno == EINTR) {
				continue;
			}

			throw std::system_error(
				errno,
				std::generic_category(),
				"waitpid"
			);
		}

		return status;
	}
}

#endif