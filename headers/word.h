#ifndef WORD_H_
#define WORD_H_

#include <string>
#include <variant>
#include <vector>

struct text_segment {
    std::string value;
};

struct variable_segment {
    std::string name;
};

using segment = std::variant<text_segment, variable_segment>;
using word = std::vector<segment>;

#endif