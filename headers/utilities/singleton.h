#ifndef SINGLETON_H_
#define SINGLETON_H_

template <typename T>
class singleton {
public:
    static T& instance() {
        static T instance;
        return instance;
    }

    singleton(const singleton&) = delete;
    singleton& operator=(const singleton&) = delete;
    singleton(singleton&&) = delete;
    singleton& operator=(singleton&&) = delete;

protected:
    singleton() = default;
    ~singleton() = default;
};

#endif