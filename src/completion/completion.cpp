
#include "readline/readline.h"

#include "completion/completion.h"
#include "completion/completions_generator.h"
#include "commands/command_factory.h"

namespace {
	char* next_entry(const char* text, int state) {
		static completions_generator current_completions(text);

		if (state == 0) {
			current_completions.reset(text);
		}

		auto next = current_completions.next();

		if (!next)
			return nullptr;

		return strdup(next->data());
	}
}

namespace completion {

	//TODO: differentiate between position 0 and args, it should only return VALID completions
	char** find_completions(const char* text, int start, int end) {
		rl_attempted_completion_over = 1;
		return rl_completion_matches(text, next_entry);
	}
};