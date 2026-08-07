#ifndef STRING_UTILITIES_H_
#define STRING_UTILITIES_H_

#include <string>
#include <vector>
#include <sstream>

namespace string_utilities {

    template <std::forward_iterator It>
    inline std::string join(It begin, It end, const char delimiter) {

        if (begin == end)
            return {};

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

};

#endif