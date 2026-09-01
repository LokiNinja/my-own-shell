#ifndef FILE_DESCRIPTOR_H_
#define FILE_DESCRIPTOR_H_

#include <fcntl.h>
#include <unistd.h>
#include <utility>

class file_descriptor {
public:
	explicit file_descriptor(int descriptor) : descriptor(descriptor) {}

	file_descriptor() = delete;
	~file_descriptor() {
		if (descriptor != UNDEFINED_DESCRIPTOR) {
			close(descriptor);
		}
	}

	file_descriptor(const file_descriptor&) = delete;
	const file_descriptor& operator=(const file_descriptor&) = delete;

	file_descriptor(file_descriptor&& other) noexcept : descriptor(std::exchange(other.descriptor, UNDEFINED_DESCRIPTOR)) {}
	const file_descriptor& operator=(file_descriptor&& other) = delete;

	int get() const { return descriptor; };

private:
	int descriptor;

	static constexpr int UNDEFINED_DESCRIPTOR = -1;
};

#endif