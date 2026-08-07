#ifndef FILE_UTILITIES_H_
#define FILE_UTILITIES_H_

#include <string>
#include <functional>
#include <filesystem>
#include <optional>
#include <string_view>

#include "string_utilities.h"

namespace fs = std::filesystem;

namespace file_utilities {

	using predicate = std::function<bool(const fs::directory_entry&)>;

	inline const static predicate IS_EXECUTABLE = [](const fs::directory_entry& entry) -> bool {

		auto permissions = entry.status().permissions();
		return ((permissions & fs::perms::owner_exec) != fs::perms::none ||
			(permissions & fs::perms::group_exec) != fs::perms::none ||
			(permissions & fs::perms::others_exec) != fs::perms::none);
	};

	inline std::optional<std::string> find(std::string_view file_name, std::string_view directory, predicate pred = [](const fs::directory_entry&) -> bool { return true;  }) {
		
		if (!fs::exists(directory) || !fs::is_directory(directory))
			return std::nullopt;

		for (const auto& it : fs::directory_iterator(directory)) {

			if (it.path().filename() != file_name)
				continue;

			if (!pred(it))
				continue;

			return std::optional(it.path().string());
		}

		return std::nullopt;
	}

	inline std::optional<std::string> find_in_path(std::string_view file_name, predicate pred = [](const fs::directory_entry&) -> bool { return true;  }) {

		const char* raw_path = std::getenv("PATH");

		if (!raw_path)
			return std::nullopt;

		std::string path(raw_path);

		std::vector<std::string> directories = string_utilities::split(path, ':');

		for (std::string_view directory : directories) {

			auto path = find(file_name, directory, pred);
			
			if (path)
				return std::optional(path);

		}
		return std::nullopt;
	}
}

#endif