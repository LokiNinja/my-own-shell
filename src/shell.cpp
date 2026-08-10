#include <iostream>

#include "shell.h"
#include "commands/command_factory.h"
#include "commands/command.h"
#include "commands/command_names.h"
#include "commands/external_command_runner.h"
#include "lexer/lexer.h"


void shell::run() {
	
	const command_factory& commands = command_factory::instance();
	std::string input;
	
	std::cout << "$ ";
	
	while (std::getline(std::cin, input)) {

		if (input == command_names::EXIT)
			break;

		std::vector<std::string> command_and_args = lexer(input).tokenize();

		if (command_and_args.empty())
			continue;

		try {
			auto to_execute = commands.get(command_and_args[0]);

			if (to_execute) {
				to_execute.value()->run(command_and_args);
			}
			else {
				external_command_runner::try_run(command_and_args);
			}
		}
		catch (const std::runtime_error& ex) {
			std::cerr << ex.what() << std::endl;
		}

		std::cout << "$ ";
	}
}