#include "posix/file_descriptor.h"

std::string file_descriptor::read() const {

	if (descriptor == -1) {
		return "";
	}

	std::string agg_output;
	char buffer[4096];

	while (true) {
		int bytes_read = ::read(descriptor, buffer, sizeof(buffer));

		if (bytes_read > 0) {
			agg_output.append(buffer, bytes_read);
			continue;
		}
		break;
	}

	return agg_output;
}

void file_descriptor::close() {
	if (descriptor != -1) {
		::close(descriptor);
		descriptor = -1;
	}
}