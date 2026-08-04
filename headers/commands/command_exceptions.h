#ifndef COMMAND_EXCEPTIONS_H_
#define COMMAND_EXCEPTIONS_H_

#include <stdexcept>

class command_error : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class command_not_found : public command_error {
public:
    using command_error::command_error;
};

class command_usage_error : public command_error {
public:
    using command_error::command_error;
};

#endif