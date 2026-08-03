#include <iostream>
#include <string>

int main() {
	
	std::string input;

	std::cout << std::unitbuf;
	std::cerr << std::unitbuf;

	std::cout << "$ ";
	std::getline(std::cin, input);

	std::cerr << input << ": command not found" << std::endl;
}
