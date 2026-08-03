#include <iostream>
#include <string>

void mainLoop() {
	std::string input;
	std::cout << "$ ";
	while (std::getline(std::cin, input)) {
		std::cerr << input << ": command not found" << std::endl;
		std::cout << "$ ";
	}
}

int main() {

	std::cout << std::unitbuf;
	std::cerr << std::unitbuf;

	mainLoop();
}
