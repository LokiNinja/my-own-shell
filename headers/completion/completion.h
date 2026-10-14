#ifndef COMPLETION_H_
#define COMPLETION_H_

#include <optional>
#include <string_view>
#include <memory>
#include <string>

#include "lexer/special_characters.h"
#include "utilities/shell_generator.h"

namespace completion {

    using completion_ptr = std::unique_ptr<shell_generator<std::string, std::string>>;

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

        std::optional<std::string_view> previous_word(int start);

        std::optional<std::string_view> find_command(int start);

        char* next_entry(const char* text, int state);

        char** find_completions(const char*, int, int);
    };

	constexpr const char* COMPLETION_QUOTE_CHARS = COMPLETION_QUOTE_CHARS_STORAGE.data();

    void initialize_completion();

}

#endif