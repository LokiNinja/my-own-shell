
#include <cstdlib>

#include "completion/completions_generator.h"
#include "commands/command_factory.h"
#include "utilities/file_utilities.h"

auto completions_generator::generate() const -> generator_type {

	const command_factory& factory = command_factory::instance();

	for (const auto name : factory.get_command_names()) {
		if (name.starts_with(get_seed()))
			co_yield std::string(name);
	}

	const char* raw_path = std::getenv("PATH");

	if (!raw_path)
		co_return;

	std::string path(raw_path);

	std::vector<std::string> directories = string_utilities::split(path, ':');

	auto& seed = get_seed();

	for (std::string_view directory : directories) {

		auto matches = file_utilities::find_all(directory, file_utilities::executable_starts_with(seed));

		for (auto match : matches) {
			co_yield fs::path(match).filename().string();
		}
	}
}