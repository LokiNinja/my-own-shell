#ifndef COMPLETION_H_
#define COMPLETION_H_

#include <memory>
#include <string>

#include "utilities/generator_base.h"

namespace completion {
    using completion_ptr = std::unique_ptr<generator_base<std::string, std::string>>;

    void initialize_completion();
}

#endif