#ifndef EXTERNAL_COMMAND_RUNNER_H_
#define EXTERNAL_COMMAND_RUNNER_H_

#include <cstdlib>

#include "../utilities/string_utilities.h"

namespace external_command_runner {

	void try_run(std::vector<std::string> &arguments) {

		auto path = file_utilities::find_in_path(arguments[0], file_utilities::IS_EXECUTABLE);

		if (!path)
			throw command_not_found(arguments[0]);

		std::string full_command = string_utilities::join(arguments.begin(), arguments.end(), ' ');

		std::system(full_command.c_str());
	}
}

#endif