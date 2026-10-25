#ifndef EXTERNAL_COMMAND_RUNNER_H_
#define EXTERNAL_COMMAND_RUNNER_H_

#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>
#include <vector>
#include <algorithm>
#include <optional>
#include <unordered_map>

#include "utilities/string_utilities.h"
#include "utilities/file_utilities.h"
#include "commands/command_exceptions.h"
#include "posix/descriptor_redirect.h"
#include "execution/background_registry.h"

class process_output;

namespace external_command_runner {

	using environment_variables = std::unordered_map<std::string, std::string>;

	enum execution_mode {
		foreground,
		background
	};

	namespace {
		enum output_mode {
			no_capture,
			capture
		};

		execution_mode current_mode = execution_mode::foreground;

		process_output try_run_internal(std::vector<std::string>& arguments, const environment_variables& env, output_mode mode = output_mode::no_capture);
	};

	void try_run(std::vector<std::string>& arguments, const environment_variables& env = {});

	process_output try_run_output(std::vector<std::string>& arguments, const environment_variables& env = {});

	void set_mode(execution_mode new_mode) noexcept;

	execution_mode get_mode() noexcept;
}

#endif