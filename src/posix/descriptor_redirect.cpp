
#include <system_error>
#include <iostream>

#include "posix/descriptor_redirect.h"

descriptor_redirect::descriptor_redirect(int source, const file_descriptor& target)
    : source(source), original_source(::dup(source)) {

    if (original_source.get() == -1) {
        throw std::system_error(errno, std::generic_category(), "dup");
    }

    if (::dup2(target.get(), source) == -1) {
        throw std::system_error(errno, std::generic_category(), "dup2");
    }
}

descriptor_redirect::~descriptor_redirect() noexcept {
    if (::dup2(original_source.get(), source) == -1) {
        std::cerr << "failed to restore descriptor " << original_source.get() << std::endl;
    }
}