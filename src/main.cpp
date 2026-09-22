#include <iostream>

#include "shell.h"


int main() {

	std::cout << std::unitbuf;
	std::cerr << std::unitbuf;

	shell my_shell;

	my_shell.run();

	return 0;
}
