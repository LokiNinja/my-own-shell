#ifndef COMPLETION_H_
#define COMPLETION_H_

#include "lexer/special_characters.h"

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

    char* next_entry(const char* text, int state);
};

namespace completion {

	constexpr const char* COMPLETION_QUOTE_CHARS = COMPLETION_QUOTE_CHARS_STORAGE.data();

	char** find_completions(const char*, int, int);
}

#endif