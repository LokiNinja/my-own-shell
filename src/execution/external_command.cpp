
#include <stdexcept>
#include <algorithm>

#include "execution/external_command.h"
#include "utilities/file_utilities.h"
#include "commands/command_exceptions.h"
#include "posix/posix_utilities.h"

external_command::external_command(std::vector<std::string> args) : arguments(std::move(args)) {

	if (arguments.size() == 0)
		throw std::invalid_argument("external_command cannot be empty");

	if (arguments[0].find('/') != std::string::npos)
		path = arguments[0];
	else
		path = file_utilities::find_first_in_path(file_utilities::named_executable(arguments[0]));

	if (!path)
		throw command_not_found(arguments[0]);
}

void external_command::operator()() {
	std::vector<char*> converted_arguments;

	converted_arguments.resize(arguments.size() + 1);

	std::transform(arguments.begin(), arguments.end(), converted_arguments.begin(), [](std::string& argument) -> char* {
		return argument.data();
	});

	posix_utilities::exit_on_failure(execv(path->c_str(), converted_arguments.data()), "execv");
}