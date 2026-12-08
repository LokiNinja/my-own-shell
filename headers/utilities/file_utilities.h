#ifndef FILE_UTILITIES_H_
#define FILE_UTILITIES_H_

#include <string>
#include <functional>
#include <filesystem>
#include <optional>
#include <string_view>
#include <vector>

#include "string_utilities.h"

namespace fs = std::filesystem;

namespace file_utilities {
	using predicate = std::function<bool(const fs::directory_entry&)>;

	inline const predicate IS_EXECUTABLE = [](const fs::directory_entry& entry) -> bool {
		auto permissions = entry.status().permissions();
		return ((permissions & fs::perms::owner_exec) != fs::perms::none ||
			(permissions & fs::perms::group_exec) != fs::perms::none ||
			(permissions & fs::perms::others_exec) != fs::perms::none);
	};

	inline const predicate ALL = [](const fs::directory_entry&) -> bool { return true;  };

	inline predicate named(std::string_view name) {
		return [name = std::string(name)](const fs::directory_entry & entry) {
			return entry.path().filename() == name;
		};
	}

	inline predicate starts_with(std::string_view name) {
		return [name = std::string(name)](const fs::directory_entry& entry) {
			return entry.path().filename().string().starts_with(name);
		};
	}

	inline predicate named_executable(std::string_view name) {
		return [name = std::string(name)](const fs::directory_entry& entry) {
			return IS_EXECUTABLE(entry) && named(name)(entry);
		};
	}

	inline predicate executable_starts_with(std::string_view name) {
		return [name = std::string(name)](const fs::directory_entry& entry) {
			return IS_EXECUTABLE(entry) && starts_with(name)(entry);
		};
	}

	inline std::optional<std::string> find_first(std::string_view directory, predicate pred = ALL) {
		if (!fs::exists(directory) || !fs::is_directory(directory)) {
			return std::nullopt;
		}

		for (const auto& it : fs::directory_iterator(directory)) {
			if (!pred(it)) {
				continue;
			}

			return std::optional(it.path().string());
		}

		return std::nullopt;
	}

	inline std::vector<std::string> find_all(std::string_view directory, predicate pred = ALL) {
		std::vector<std::string> results;
		
		if (!fs::exists(directory) || !fs::is_directory(directory)) {
			return results;
		}

		for (const auto& it : fs::directory_iterator(directory)) {
			if (pred(it)) {
				results.push_back(it.path().string());
			}
		}

		return results;
	}

	inline std::optional<std::string> find_first_in_path(predicate pred = ALL) {
		const char* raw_path = std::getenv("PATH");

		if (!raw_path) {
			return std::nullopt;
		}

		std::string path(raw_path);
		std::vector<std::string> directories = string_utilities::split(path, ':');

		for (std::string_view directory : directories) {
			auto path = find_first(directory, pred);
		
			if (path.has_value()) {
				return path;
			}
		}

		return std::nullopt;
	}
}

#endif