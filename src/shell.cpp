#include <string>
#include <iostream>

#include "../headers/shell.h"

void shell::run() {
	std::string input;
	std::cout << "$ ";
	while (std::getline(std::cin, input)) {

		if (input == "exit")
			break;
		else if (input.starts_with("echo ")) {
			std::cout << input.erase(0, 5) << std::endl;
		}
		else
			std::cerr << input << ": command not found" << std::endl;

		std::cout << "$ ";
	}
}