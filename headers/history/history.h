#ifndef HISTORY_H_
#define HISTORY_H_

#include <string>
#include <vector>

namespace history {

	void initialize_history();
	void add_history(const std::string& text);
	std::vector<std::string> get_history();
	void add_history_from_file(const std::string& file_name);
}

#endif