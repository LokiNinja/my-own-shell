#include "readline/readline.h"

#include "completion/customs_generator.h"
#include "completion/completion_registry.h"
#include "execution/external_command_runner.h"
#include "execution/external_command.h"
#include "utilities/string_utilities.h"
#include "posix/process_output.h"

auto customs_generator::generate() const -> generator_type {

	auto script = completion_registry::instance().get(command_name);
	
	std::vector<std::string> arguments = { std::string(*script), std::string(command_name),
		std::string(seed), previous_word };

	external_command_runner::environment_variables vars = {
		{ "COMP_LINE", rl_line_buffer},
		{ "COMP_POINT", std::to_string(rl_point) }
	};

	external_command to_run(std::move(arguments));

	process_output output = external_command_runner::try_run_output(to_run, vars);

	std::string flat_completions = output.read();

	auto completions = string_utilities::split(flat_completions, '\n');

	for (auto next_completion : completions) {
		string_utilities::trim(next_completion);

		if (next_completion.empty())
			continue;

		if (next_completion.starts_with(seed))
			co_yield next_completion;
	}
}