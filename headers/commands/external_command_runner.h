#ifndef EXTERNAL_COMMAND_RUNNER_H_
#define EXTERNAL_COMMAND_RUNNER_H_

#include <cstdlib>

#include "../utilities/string_utilities.h"

namespace external_command_runner {

	void try_run(std::vector<std::string> &command_and_args) {

		std::string full_command = string_utilities::join(command_and_args.begin(), command_and_args.end(), ' ');

		std::system(full_command.c_str());
	}
}

#endif