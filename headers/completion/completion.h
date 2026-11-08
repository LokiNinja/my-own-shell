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

    void initialize_completion();

}

#endif