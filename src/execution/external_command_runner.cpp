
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

		pid_t run_internal(executable& command, const environment_variables& env) {

			pid_t pid = posix_utilities::fork_process();
			
			if (pid == 0) {
				posix_utilities::set_env_variables(env);

				command();
				
				std::cout.flush();
				std::cerr.flush();
				
				_exit(0);
			}

			return pid;
		}
	};

	pid_t run(executable& command, const environment_variables& env, process_output::wait_mode mode) {
		pid_t pid = run_internal(command, env);
		
		if (mode == process_output::wait_mode::wait) {
			posix_utilities::wait_for_process(pid);
		}

		return pid;
	}

	process_output run_with_output(executable& command, const environment_variables& env, process_output::wait_mode mode) {

		auto [read, write] = posix_utilities::create_pipe();

		auto wrapped_command = [&]() {
			read.close();
			descriptor_redirect redirect(1, write);
			write.close();
			command();
		};

		pid_t pid = run_internal(wrapped_command, env);

		return process_output(std::move(read), pid, mode);
	}

	void run_pipeline(executable& left_command, executable& right_command, const environment_variables& env) {
		
		auto [read, write] = posix_utilities::create_pipe();

		auto wrapped_left_command = [&]() {
			descriptor_redirect write_pipe(1, write);
			write.close();
			read.close();
			left_command();
		};

		pid_t left_pid = run_internal(wrapped_left_command, env);

		auto wrapped_right_command = [&]() {
			descriptor_redirect read_pipe(0, read);
			write.close();
			read.close();
			right_command();
		};

		pid_t right_pid = run_internal(wrapped_right_command, env);

		read.close();
		write.close();

		posix_utilities::wait_for_process(left_pid);
		posix_utilities::wait_for_process(right_pid);
	}
};

#undef EXIT_ON_FAILURE