#ifndef SHELL_H_
#define SHELL_H_

#include <vector>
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

};

#endif