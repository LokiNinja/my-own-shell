#ifndef FILE_DESCRIPTOR_H_
#define FILE_DESCRIPTOR_H_

#include <fcntl.h>
#include <unistd.h>
#include <utility>
#include <string>

class file_descriptor {
public:
	explicit file_descriptor(int descriptor) : descriptor(descriptor) {}

	file_descriptor() : descriptor(-1) {}
	~file_descriptor() noexcept {
		close();
	}

	file_descriptor(const file_descriptor&) = delete;
	const file_descriptor& operator=(const file_descriptor&) = delete;

	file_descriptor(file_descriptor&& other) noexcept : descriptor(std::exchange(other.descriptor, -1)) {}
	file_descriptor& operator=(file_descriptor&& other) noexcept {
		if (this != &other) {
			close();
			descriptor = std::exchange(other.descriptor, -1);
		}

		return *this;
	}

	int get() const noexcept { return descriptor; };

	std::string read() const;
	void close();
private:
	int descriptor;
};

#endif