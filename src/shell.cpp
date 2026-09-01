#include <iostream>

#include "shell.h"
#include "lexer/lexer.h"
#include "parser/parser.h"


void shell::run() {
	
	std::string input;
	
	std::cout << "$ ";
	
	while (std::getline(std::cin, input)) {

		if (input == "exit")
			break;

		auto tokens = lexer(std::move(input)).tokenize();

		if (tokens.empty())
			continue;

		try {
			auto root = parser(tokens).parse();
			root->execute();
		}
		catch (const std::runtime_error& ex) {
			std::cerr << ex.what() << std::endl;
		}

		std::cout << "$ ";
	}
}