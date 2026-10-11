#ifndef DESCRIPTOR_REDIRECT_H_
#define DESCRIPTOR_REDIRECT_H_

#include "file_descriptor.h"

class descriptor_redirect {
public:
    descriptor_redirect() = delete;

    descriptor_redirect(int source, const file_descriptor& target);

    ~descriptor_redirect() noexcept;

    descriptor_redirect(descriptor_redirect&&) = delete;
    descriptor_redirect& operator=(descriptor_redirect&&) = delete;


    descriptor_redirect(const descriptor_redirect&) = delete;
    descriptor_redirect& operator=(const descriptor_redirect&) = delete;

private:
    int source;
    file_descriptor original_source;
};

#endif