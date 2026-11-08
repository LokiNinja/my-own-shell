
#include "readline/readline.h"

#include "completion/completion.h"
#include "completion/completion_registry.h"
#include "completion/completions_generator.h"
#include "completion/customs_generator.h"
#include "commands/command_factory.h"
#include "utilities/string_utilities.h"

namespace completion {

	namespace {

		template <std::size_t N>
		constexpr auto array_to_c_string(const std::array<const char, N>& chars) {
			std::array<char, N + 1> result{};

			for (std::size_t i = 0; i < N; ++i) {
				result[i] = chars[i];
			}

			result[N] = '\0';
			return result;
		}

		constexpr auto COMPLETION_QUOTE_CHARS_STORAGE =
			array_to_c_string(special_characters::QUOTES);

		constexpr const char* COMPLETION_QUOTE_CHARS = COMPLETION_QUOTE_CHARS_STORAGE.data();

		completion_ptr current_generator = std::make_unique<completions_generator>("");

		char* next_entry(const char* text, int state) {

			auto next = current_generator->next();

			if (!next)
				return nullptr;

			return strdup(next->data());
		}

		std::optional<std::string_view> previous_word(int start) {
			auto input = string_utilities::trim(
				std::string_view(rl_line_buffer, start)
			);

			if (input.empty())
				return std::nullopt;

			auto end = std::find_if(input.rbegin(), input.rend(), [](unsigned char c) {
				return std::isspace(c);
				});

			return std::string_view(end.base(), input.end());
		}

		std::optional<std::string_view> find_command(int start) {

			auto input = string_utilities::trim(
				std::string_view(rl_line_buffer, start)
			);

			if (input.empty())
				return std::nullopt;

			auto end = std::find_if(input.begin(), input.end(), [](unsigned char c) {
				return std::isspace(c);
				});

			return input.substr(0, std::distance(input.begin(), end));
		}

		char** find_completions(const char* text, int start, int end) {

			rl_attempted_completion_over = 0;

			auto command = find_command(start);

			if (!command) {
				current_generator = std::make_unique<completions_generator>(text);
				return rl_completion_matches(text, next_entry);
			}

			auto completion_script = completion_registry::instance().get(*command);

			if (completion_script) {
				auto prev_word = previous_word(start);
				current_generator = std::make_unique<customs_generator>(*command, *prev_word, text);;
				return rl_completion_matches(text, next_entry);
			}

			return nullptr;
		}
	}

	void initialize_completion() {
		rl_completer_quote_characters = COMPLETION_QUOTE_CHARS;

		rl_attempted_completion_function = find_completions;
	}
};