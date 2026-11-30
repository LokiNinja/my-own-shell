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
}