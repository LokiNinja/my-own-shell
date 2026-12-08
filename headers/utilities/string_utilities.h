#ifndef STRING_UTILITIES_H_
#define STRING_UTILITIES_H_

#include <string>
#include <vector>
#include <sstream>
#include <string_view>
#include <algorithm>
#include <functional>

namespace string_utilities {
    template <std::forward_iterator It>
    inline std::string join(It begin, It end, std::string_view delimiter) {

        if (begin == end) {
            return {};
        }

        std::string result = *begin++;

        while (begin != end) {
            result += delimiter;
            result += *begin++;
        }

        return result;
    }

    inline std::vector<std::string> split(const std::string& to_split, const char delimiter) {
        std::stringstream ss(to_split);
        std::string token;
        std::vector<std::string> result;

        while (std::getline(ss, token, delimiter)) {
            result.push_back(token);
        }

        return result;
    }

    inline std::string_view trim(std::string_view str) {
        while (!str.empty() && std::isspace(static_cast<unsigned char>(str.front()))) {
            str.remove_prefix(1);
        }

        while (!str.empty() && std::isspace(static_cast<unsigned char>(str.back()))) {
            str.remove_suffix(1);
        }

        return str;
    }

    inline void trim(std::string& str) {
        auto is_not_space = [](unsigned char c) {
            return !std::isspace(c);
        };

        str.erase(
            str.begin(),
            std::find_if(str.begin(), str.end(), is_not_space)
        );

        str.erase(
            std::find_if(str.rbegin(), str.rend(), is_not_space).base(),
            str.end()
        );
    }

    template<std::size_t N>
    struct fixed_string {
        char value[N];

        consteval fixed_string(const char(&str)[N]) {
            for (std::size_t i = 0; i < N; i++) {
                value[i] = str[i];
            }
        }

        constexpr operator std::string_view() const {
            return { value, N - 1 };
        }
    };

    struct string_view_hasher {
        using is_transparent = void;

        std::size_t operator()(std::string_view to_hash) const {
            return std::hash<std::string_view>{}(to_hash);
        }
    };
};

#endif