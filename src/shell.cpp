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
#include "execution/execution_context.h"
#include "utilities/string_utilities.h"


void shell::run() {

	completion::initialize_completion();
	
	while (true) {

		update_jobs();

		auto input_opt = get_input("$ ");

		execution_context context;

		if (!input_opt)
			break;

		if ((*input_opt).empty())
			continue;

		context.source = *input_opt;

		string_utilities::trim(context.source);

		if (context.source == command_factory::EXIT)
			break;

		auto tokens = lexer(context.source).tokenize();

		if (tokens.empty())
			continue;

		try {
			auto root = parser(tokens).parse();
			root->execute(context);
		}
		catch (const std::exception& ex) {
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

void shell::update_jobs() const {
	auto& jobs_registry = background_registry::instance();
	
	jobs_registry.reap();

	jobs_registry.print([](const background_job& job) {
		return job.status == background_job::statuses::DONE;
	});

}