#ifndef HISTORY_H_
#define HISTORY_H_

#include <string>
#include <vector>

namespace history {
	std::vector<std::string> get_history();

	void initialize_history();
	void shutdown_history();
	void add_history(const std::string& text);
	void read_history_from_file(const std::string& file_name);
	void write_history_to_file(const std::string& file_name);
	void append_history_to_file(const std::string& file_name);
}

#endif