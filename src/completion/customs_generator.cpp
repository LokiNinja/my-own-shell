
#include "completion/customs_generator.h"
#include "completion/completion_registry.h"
#include "commands/external_command_runner.h"
#include "utilities/string_utilities.h"

auto customs_generator::generate() const -> generator_type {
	
	std::vector<std::string> arguments = { std::string(script) };

	process_output output = external_command_runner::try_run_output(arguments);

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