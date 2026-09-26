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

	bool is_command_position(int start) {

		for (int current_pos = 0; current_pos < start; current_pos++) {
			if (!std::isspace(static_cast<unsigned char>(rl_line_buffer[current_pos]))) {
				return false;
			}
		}

		return true;
	}

	char** find_completions(const char* text, int start, int end) {

		if (is_command_position(start)) {
			rl_attempted_completion_over = 1;
			return rl_completion_matches(text, next_entry);
		}

		rl_attempted_completion_over = 0;
		return nullptr;
	}
}

namespace completion {

	void initialize_completion() {
		rl_completer_quote_characters = completion::COMPLETION_QUOTE_CHARS;

		rl_attempted_completion_function = find_completions;
	}
};