#ifndef COMMAND_EXCEPTIONS_H_
#define COMMAND_EXCEPTIONS_H_

#include <stdexcept>
#include <string>
#include <algorithm>

class command_error : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class command_failed_error : public command_error {
public:
    explicit command_failed_error(std::string_view command_name) : command_error(build_message(command_name)) {}

private:
    static std::string build_message(std::string_view command_name) {
        return std::string(command_name) + ": failed";
    }
};

class command_not_found : public command_error {
public:
    explicit command_not_found(std::string_view command_name) : command_error(build_message(command_name)) {}

private:
    static std::string build_message(std::string_view command_name) {
        return std::string(command_name) + ": not found";
    }
};

class invalid_argument_count : public command_error {
public:
    explicit invalid_argument_count(std::string_view command_name, const std::vector<std::string_view>& argument_names) : command_error(build_message(command_name, argument_names)) {}

private:
    static std::string build_message(std::string_view command_name, const std::vector<std::string_view>& argument_names) {

        std::string message = "invalid number of arguments. usage: " + std::string(command_name);

        std::ranges::for_each(argument_names, [&message](std::string_view next_argument) {
            message += " <" + std::string(next_argument) + ">";
        });
        
        return message;
    }
};

#endif