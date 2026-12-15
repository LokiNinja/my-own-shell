#include <iostream>

#include "readline/readline.h"

#ifdef whitespace
#undef whitespace
#endif

#include "shell.h"
#include "lexer/lexer.h"
#include "parser/parser.h"
#include "completion/completion.h"
#include "history/history.h"
#include "commands/command_factory.h"
#include "execution/background_registry.h"
#include "execution/execution_context.h"
#include "utilities/string_utilities.h"


void shell::run() {

	completion::initialize_completion();
	history::initialize_history();
	
	while (true) {

		background_registry::instance().update([](const background_job& job) {
			return job.status == background_job::statuses::DONE;
		});

		auto input_opt = get_input("$ ");

		execution_context context;

		if (!input_opt)
			break;

		if ((*input_opt).empty())
			continue;

		context.source = *input_opt;

		string_utilities::trim(context.source);

		if (context.source == command_factory::EXIT) {
			history::add_history(std::string(command_factory::EXIT));
			break;
		}

		history::add_history(context.source);

		try {
			auto tokens = lexer(context.source).tokenize();

			if (tokens.empty())
				continue;

			auto root = parser(tokens).parse();
			root->execute(context);
		}
		catch (const std::exception& ex) {
			std::cerr << ex.what() << std::endl;
		}
	}

	history::shutdown_history();
}

std::optional<std::string> shell::get_input(std::string&& prompt) const {
	
	char* line = readline(prompt.c_str());

	if (line == nullptr)
		return std::nullopt;

	std::string input(line);
	free(line);

	return input;
}