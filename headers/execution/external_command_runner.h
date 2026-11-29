#ifndef EXTERNAL_COMMAND_RUNNER_H_
#define EXTERNAL_COMMAND_RUNNER_H_

#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

#include "posix/process_output.h"

using executable = std::function<void()>;
using environment_variables = std::unordered_map<std::string, std::string>;

namespace external_command_runner {

	int run(const executable& command,
		const environment_variables& env = {},
		process_output::wait_mode wait = process_output::wait_mode::wait);

	process_output run_with_output(const executable& command,
		const environment_variables& env = {},
		process_output::wait_mode wait = process_output::wait_mode::wait);

	void run_pipeline(const std::vector<executable>& pipeline,
		const environment_variables& env = {});
}

#endif