
#include <system_error>
#include <cerrno>
#include <optional>
#include <iostream>
#include <ranges>
#include <utility>

#include "execution/external_command_runner.h"
#include "posix/process_output.h"
#include "posix/file_descriptor.h"
#include "posix/descriptor_redirect.h"
#include "posix/posix_utilities.h"

namespace external_command_runner {

	namespace {

		pid_t run_internal(const executable& command, const environment_variables& env) {

			pid_t pid = posix_utilities::fork_process();
			
			if (pid == 0) {
				posix_utilities::set_env_variables(env);

				try {
					command();
				}
				catch (const std::exception& e) {
					std::cerr << e.what() << std::endl;
				}
				
				std::cout.flush();
				std::cerr.flush();
				
				_exit(0);
			}

			return pid;
		}
	};

	pid_t run(const executable& command, const environment_variables& env, process_output::wait_mode mode) {
		pid_t pid = run_internal(command, env);
		
		if (mode == process_output::wait_mode::wait) {
			posix_utilities::wait_for_process(pid);
		}

		return pid;
	}

	process_output run_with_output(const executable& command, const environment_variables& env, process_output::wait_mode mode) {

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

	void run_pipeline(const std::vector<executable>& pipeline, const environment_variables& env) {

		std::optional<file_descriptor> previous_read;
		std::vector<pid_t> pids;
		pids.reserve(pipeline.size());

		for (auto [index, command] : std::views::enumerate(std::as_const(pipeline))) {

			auto [read, write] = posix_utilities::create_pipe();

			auto wrapped_command = [&, index]() {

				std::optional<descriptor_redirect> read_pipe;
				std::optional<descriptor_redirect> write_pipe;

				if (previous_read) {
					read_pipe.emplace(0, *previous_read);
					previous_read->close();
				}

				if (index < pipeline.size() - 1) {
					write_pipe.emplace(1, write);
				}

				read.close();
				write.close();

				command();
			};

			pid_t pid = run_internal(wrapped_command, env);

			pids.push_back(pid);

			previous_read = std::move(read);

			read.close();
			write.close();
		}

		for (auto pid : pids) {
			posix_utilities::wait_for_process(pid);
		}
	}
};