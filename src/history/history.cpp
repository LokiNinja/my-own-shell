#include <system_error>
#include <filesystem>
#include <iostream>
#include <optional>

#include "readline/history.h"

#include "history/history.h"
#include "posix/posix_utilities.h"

namespace {
	int cursor = 0;

	bool valid_hist_file(std::optional<std::string> history_file) {
		return history_file && !history_file->empty() &&
			std::filesystem::is_regular_file(*history_file);
	}
}

namespace history {

	void initialize_history() {
		::using_history();

		auto history_file = posix_utilities::get_env_var("HISTFILE");

		if (valid_hist_file(history_file)) {
			
			try {
				read_history_from_file(*history_file);
			}
			catch (const std::system_error& err) {
				std::cout << "failed to load history" << std::endl;
			}
			
			cursor = get_history().size();
		}

	}

	void shutdown_history() {
		auto history_file = posix_utilities::get_env_var("HISTFILE");

		if (valid_hist_file(history_file)) {

			try {
				append_history_to_file(*history_file);
			}
			catch (const std::system_error& err) {
				std::cout << "failed to write history" << std::endl;
			}
		}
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

	void read_history_from_file(const std::string& file_name) {
		auto result = ::read_history(file_name.c_str());

		if (result != 0) {
			throw std::system_error(
				result,
				std::generic_category(),
				"read_history"
			);
		}
	}

	void write_history_to_file(const std::string& file_name) {
		auto result = ::write_history(file_name.c_str());
		
		if (result != 0) {
			throw std::system_error(
				result,
				std::generic_category(),
				"write_history"
			);
		}
	}

	void append_history_to_file(const std::string& file_name) {

		int to_append = get_history().size() - cursor;
		auto result = ::append_history(to_append, file_name.c_str());

		if (result != 0) {
			throw std::system_error(
				result,
				std::generic_category(),
				"write_history"
			);
		}

		cursor += to_append;
	}
}