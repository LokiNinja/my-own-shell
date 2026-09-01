
#include <system_error>

#include "parser/parser_nodes/stdout_redirect_node.h"
#include "posix/descriptor_redirect.h"

void stdout_redirect_node::execute() {

	constexpr static int MODE = S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH;
	constexpr static int FLAGS = O_CREAT | O_TRUNC | O_WRONLY;

	int output_descriptor = open(filename.c_str(), FLAGS, MODE);

	if (output_descriptor == -1) {
		throw std::system_error(errno, std::generic_category(), "open");
	}

	const file_descriptor output_file(output_descriptor);

	const descriptor_redirect redirect_output(STDOUT_DESCRIPTOR, output_file);

	command->execute();
}