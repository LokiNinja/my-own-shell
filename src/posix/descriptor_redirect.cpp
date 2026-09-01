
#include <system_error>
#include <iostream>

#include "posix/descriptor_redirect.h"

descriptor_redirect::descriptor_redirect(int target_descriptor, const file_descriptor& replacement_descriptor)
    : target_descriptor(target_descriptor), saved_descriptor(dup(target_descriptor)) {

    if (saved_descriptor.get() == -1) {
        throw std::system_error(errno, std::generic_category(), "dup");
    }

    if (dup2(replacement_descriptor.get(), target_descriptor) == -1) {
        throw std::system_error(errno, std::generic_category(), "dup2");
    }
}

descriptor_redirect::~descriptor_redirect() noexcept {
    if (dup2(saved_descriptor.get(), target_descriptor) == -1) {
        std::cerr << "failed to restore descriptor " << saved_descriptor.get() << std::endl;
    }
}