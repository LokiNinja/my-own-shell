#ifndef EXTERNAL_COMMAND_RUNNER_H_
#define EXTERNAL_COMMAND_RUNNER_H_

#include <functional>
#include <string>
#include <unordered_map>

class process_output;

namespace external_command_runner {

	enum wait_mode {
		wait,
		no_wait
	};

	using environment_variables = std::unordered_map<std::string, std::string>;

	int try_run(const std::function<void()>& command, const environment_variables& env = {}, wait_mode wait = wait_mode::wait);

	process_output try_run_output(const std::function<void()>& command, const environment_variables& env = {}, wait_mode wait = wait_mode::wait);
}

#endif