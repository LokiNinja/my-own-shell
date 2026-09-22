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
		if (descriptor != -1) {
			close(descriptor);
		}
	}

	file_descriptor(const file_descriptor&) = delete;
	const file_descriptor& operator=(const file_descriptor&) = delete;

	file_descriptor(file_descriptor&& other) noexcept : descriptor(std::exchange(other.descriptor, -1)) {}
	const file_descriptor& operator=(file_descriptor&& other) = delete;

	int get() const { return descriptor; };

private:
	int descriptor;
};

#endif