#ifndef SHELL_H_
#define SHELL_H_

#include <optional>
#include <string>

class shell {
public:
    shell() = default;
    ~shell() = default;

    shell(const shell&) = delete;
    shell& operator=(const shell&) = delete;

    shell(shell&&) = delete;
    shell& operator=(shell&&) = delete;

    void run();

private:
    std::optional<std::string> get_input(std::string&& prompt) const;
    void initialize_readline() const;
    void update_jobs() const;
};

#endif