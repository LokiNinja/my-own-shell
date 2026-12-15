
#include <system_error>

#include "parser/parser_nodes/redirect_node.h"
#include "posix/descriptor_redirect.h"
#include "variables/variable_utilities.h"

void redirect_node::execute(execution_context& context) {
	constexpr static int MODE = S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH;
	int flags = O_CREAT | O_WRONLY;

	switch (mode) {
		case file_mode::truncate:
			flags |= O_TRUNC;
			break;
		default:
			flags |= O_APPEND;
	}
	
	auto expanded_filename = variable_utilities::expand(filename);
	
	if (!expanded_filename) {
		throw std::runtime_error("ambiguous redirect");
	}

	int output_descriptor = ::open(expanded_filename->c_str(),
		flags, MODE);

	if (output_descriptor == -1) {
		throw std::system_error(errno, std::generic_category(), "open");
	}

	const file_descriptor output_file(output_descriptor);
	const descriptor_redirect redirect_output(descriptor, output_file);

	command->execute(context);
}