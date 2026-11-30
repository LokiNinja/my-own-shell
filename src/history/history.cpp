#include <system_error>

#include "readline/history.h"

#include "history/history.h"

namespace history {

	void initialize_history() {
		::using_history();
	}

	void add_history(const std::string& text) {
		::add_history(text.c_str());
	}

	std::vector<std::string> get_history() {

		std::vector<std::string> history_vector;
		auto** raw_history = ::history_list();

		if (raw_history) {
			for (auto** i = raw_history; *i != nullptr; i++) {
				history_vector.emplace_back((*i)->line);
			}
		}

		return history_vector;
	}

	void add_history_from_file(const std::string& file_name) {
		if (::read_history(file_name.c_str()) != 0) {
			throw std::system_error(
				errno,
				std::generic_category(),
				"read_history"
			);
		}
	}

	void write_history_to_file(const std::string& file_name) {
		if (::write_history(file_name.c_str()) != 0) {
			throw std::system_error(
				errno,
				std::generic_category(),
				"write_history"
			);
		}
	}

	void append_history_to_file(const std::string& file_name) {
		static int cursor = 0;

		int to_append = get_history().size() - cursor;

		if (::append_history(to_append, file_name.c_str()) != 0) {
			throw std::system_error(
				errno,
				std::generic_category(),
				"write_history"
			);
		}

		cursor += to_append;
	}
}