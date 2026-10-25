

#include "execution/external_command_runner.h"
#include "posix/process_output.h"
#include "posix/file_descriptor.h"
#include "posix/descriptor_redirect.h"

#define EXIT_ON_FAILURE(expr) \
    do { \
        if ((expr) == -1) { \
            std::perror(#expr); \
            _exit(1); \
        } \
    } while (false)

namespace external_command_runner {

	namespace {

		process_output try_run_internal(std::vector<std::string>& arguments, const environment_variables& env, output_mode mode) {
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

			if (pid == 0) {

				::close(read_write[0]);

				std::optional<descriptor_redirect> redirect;

				if (mode == output_mode::capture) {
					write = file_descriptor(read_write[1]);
					redirect.emplace(1, write);
				}
				else {
					::close(read_write[1]);
				}

				for (auto [key, value] : env) {
					EXIT_ON_FAILURE(::setenv(key.c_str(), value.c_str(), 1));
				}

				EXIT_ON_FAILURE(::execv(path.value().c_str(), converted_arguments.data()));
			}

			::close(read_write[1]);

			if (mode == output_mode::capture) {
				read = file_descriptor(read_write[0]);
			}
			else {
				::close(read_write[0]);
			}

			if (current_mode == execution_mode::background) {
				auto& registry = background_registry::instance();
				auto local_id = registry.add_job(pid);
				registry.print(local_id);
			}

			return process_output(std::move(read), pid, current_mode);
		}
	};

	void try_run(std::vector<std::string>& arguments, const environment_variables& env) {
		try_run_internal(arguments, env, output_mode::no_capture);
	}

	process_output try_run_output(std::vector<std::string>& arguments, const environment_variables& env) {
		return try_run_internal(arguments, env, output_mode::capture);
	}

	void set_mode(execution_mode new_mode) noexcept {
		current_mode = new_mode;
	}

	execution_mode get_mode() noexcept {
		return current_mode;
	}

};

#undef EXIT_ON_FAILURE