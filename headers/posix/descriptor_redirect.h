#ifndef DESCRIPTOR_REDIRECT_H_
#define DESCRIPTOR_REDIRECT_H_

#include "file_descriptor.h"

class descriptor_redirect {
public:
    descriptor_redirect() = delete;

    descriptor_redirect(int target_descriptor, const file_descriptor& replacement_descriptor);

    ~descriptor_redirect() noexcept;

    descriptor_redirect(descriptor_redirect&&) = delete;
    descriptor_redirect& operator=(descriptor_redirect&&) = delete;


    descriptor_redirect(const descriptor_redirect&) = delete;
    descriptor_redirect& operator=(const descriptor_redirect&) = delete;

private:
    int target_descriptor;
    file_descriptor saved_descriptor;
};

#endif