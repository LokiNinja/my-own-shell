#include <iostream>
#include <algorithm>
#include <sstream>

#include "shell.h"
#include "commands/command_exceptions.h"
#include "commands/command_factory.h"
#include "commands/command.h"
#include "commands/command_names.h"
#include "utilities/file_utilities.h"


void shell::run() {
	
	const command_factory& commands = command_factory::instance();
	std::string input;
	
	std::cout << "$ ";
	
	while (std::getline(std::cin, input)) {

		if (input == command_names::EXIT)
			break;

		std::vector<std::string> command_and_args = process_input(input);

		if (command_and_args.size() == 0)
			continue;
		try {
			try {
				command_ptr<command> to_execute = commands.get(command_and_args[0]);
				to_execute->run(command_and_args);
			}
			catch (const command_not_found& ex) {
				auto path = file_utilities::find_in_path(command_and_args[0], file_utilities::IS_EXECUTABLE);

				if (!path)
					throw command_not_found(command_and_args[0]);
			}
		}
		catch (const command_not_found& ex) {
			std::cerr << ex.what() << ": not found" << std::endl; 
		}
		catch (const std::runtime_error& ex) {
			std::cerr << ex.what() << std::endl;
		}

		std::cout << "$ ";
	}
}

std::vector<std::string> shell::process_input(const std::string& input) {
	std::vector<std::string> tokens;

	std::istringstream iss(input);
	std::string token;

	while (iss >> token) {
		tokens.push_back(std::move(token));
	}

	return tokens;
}