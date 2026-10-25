#include <iostream>

#include "readline/readline.h"

#ifdef whitespace
#undef whitespace
#endif

#include "shell.h"
#include "lexer/lexer.h"
#include "parser/parser.h"
#include "completion/completion.h"
#include "commands/command_factory.h"
#include "execution/background_registry.h"


void shell::run() {

	completion::initialize_completion();
	
	while (true) {

		auto input_opt = get_input("$ ");

		background_registry::instance().reap();

		if (!input_opt)
			break;

		std::string input = *input_opt;

		if (input.empty())
			continue;

		if (input == command_factory::EXIT)
			break;

		auto tokens = lexer(std::move(input)).tokenize();

		if (tokens.empty())
			continue;

		try {
			auto root = parser(tokens).parse();
			root->execute();
		}
		catch (const std::runtime_error& ex) {
			std::cerr << ex.what() << std::endl;
		}
	}
}

std::optional<std::string> shell::get_input(std::string&& prompt) const {
	
	char* line = readline(prompt.c_str());

	if (line == nullptr)
		return std::nullopt;

	std::string input(line);
	free(line);

	return input;
}