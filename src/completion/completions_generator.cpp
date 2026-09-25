
#include <cstdlib>

#include "completion/completions_generator.h"
#include "commands/command_factory.h"
#include "utilities/file_utilities.h"

void completions_generator::reset(const std::string& text) {
	// Workaround for GCC 14.2 libstdc++ std::generator
	// move-assignment bug (PR118196).
	current.reset();
	generator.reset();

	prefix = text;

	generator.emplace(generate());
	current.emplace(generator->begin());
}

std::optional<std::string> completions_generator::next() {
	if (*current == generator->end()) {
		return std::nullopt;
	}

	auto result = **current;
	(*current)++;

	return result;
}

generator_type completions_generator::generate() const {

	const command_factory& factory = command_factory::instance();

	for (const auto name : factory.get_command_names()) {
		if (name.starts_with(prefix))
			co_yield std::string(name);
	}

	const char* raw_path = std::getenv("PATH");

	if (!raw_path)
		co_return;

	std::string path(raw_path);

	std::vector<std::string> directories = string_utilities::split(path, ':');

	for (std::string_view directory : directories) {

		auto matches = file_utilities::find_all(directory, file_utilities::executable_starts_with(prefix));

		for (auto match : matches) {
			co_yield fs::path(match).filename().string();
		}
	}
}