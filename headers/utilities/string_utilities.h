#ifndef STRING_UTILITIES_H_
#define STRING_UTILITIES_H_

#include <string>
#include <vector>

namespace string_utilities {

    template <std::forward_iterator It>
	std::string join(It begin, It end) {
        
        if (begin == end)
            return {};

        std::string result = *begin++;

        while (begin != end) {
            result += ' ';
            result += *begin++;
        }

        return result;
	}

};

#endif