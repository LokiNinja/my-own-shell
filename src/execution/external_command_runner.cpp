
#include <system_error>
#include <cerrno>
#include <optional>
#include <iostream>

#include "execution/external_command_runner.h"
#include "posix/process_output.h"
#include "posix/file_descriptor.h"
#include "posix/descriptor_redirect.h"
#include "posix/posix_utilities.h"

namespace external_command_runner {

	namespace {

		enum output_mode {
			no_capture,
			capture
		};

		struct run_flags {
			output_mode capture;
			wait_mode wait;
		};

		process_output try_run_internal(const std::function<void()>& command, const environment_variables& env, const run_flags& flags) {

			int read_write[2];

			if (::pipe(read_write) != 0) {
				throw std::system_error(
					errno,
					std::generic_category(),
					"pipe"
				);
			}

			file_descriptor read(-1);
			file_descriptor write(-1);

			std::cout.flush();
			std::cerr.flush();

			pid_t pid = ::fork();

			if (pid == -1) {
				::close(read_write[0]);
				::close(read_write[1]);
				throw std::system_error(
					errno,
					std::generic_category(),
					"fork"
				);
			}

			if (pid == 0) {

				::close(read_write[0]);

				std::optional<descriptor_redirect> redirect;

				if (flags.capture == output_mode::capture) {
					write = file_descriptor(read_write[1]);
					redirect.emplace(1, write);
				}
				else {
					::close(read_write[1]);
				}

				for (auto [key, value] : env) {
					posix_utilities::exit_on_failure(::setenv(key.c_str(), value.c_str(), 1), "setenv");
				}

				command();
				std::cout.flush();
				std::cerr.flush();
				_exit(0);
			}

			::close(read_write[1]);

			if (flags.capture == output_mode::capture) {
				read = file_descriptor(read_write[0]);
			}
			else {
				::close(read_write[0]);
			}

			return process_output(std::move(read), pid, flags.wait);
		}
	};

	int try_run(const std::function<void()>& command, const environment_variables& env, wait_mode mode) {
		run_flags flags = {
			output_mode::no_capture,
			mode
		};

		auto output = try_run_internal(command, env, flags);
		return output.get_process_id();
	}

	process_output try_run_output(const std::function<void()>& command, const environment_variables& env, wait_mode mode) {
		run_flags flags = {
			output_mode::capture,
			mode
		};

		return try_run_internal(command, env, flags);
	}
};

#undef EXIT_ON_FAILURE