#ifndef POSIX_UTILITIES_H_
#define POSIX_UTILITIES_H_

#include <unistd.h>
#include <cstdio>

namespace posix_utilities {

    inline void exit_on_failure(int result, const char* operation) {
        if (result == -1) {
            std::perror(operation);
            _exit(1);
        }
    }
}

#endif