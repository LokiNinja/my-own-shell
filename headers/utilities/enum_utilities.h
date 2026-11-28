#ifndef ENUM_UTILITIES_H_
#define ENUM_UTILITIES_H_

#include <ostream>
#include <type_traits>
#include <utility>

template <class T>
	requires std::is_enum_v<T>
std::ostream& operator<<(std::ostream& os, T type) {
	return os << std::to_underlying(type);
}

#endif