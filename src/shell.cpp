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


void shell::run() {

	initialize_readline();
	
	while (true) {

		auto input_opt = get_input("$ ");

		if (!input_opt.has_value())
			break;

		std::string input = input_opt.value();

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

void shell::initialize_readline() const {

	rl_completer_quote_characters = completion::COMPLETION_QUOTE_CHARS;

	rl_attempted_completion_function = completion::find_completions;
}