
#include "completion/completions_generator.h"
#include "commands/command_factory.h"

void completions_generator::reset(std::string_view text) {
	// Workaround for GCC 14.2 libstdc++ std::generator
	// move-assignment bug (PR118196).
	current.reset();
	generator.reset();

	prefix = text;

	generator.emplace(generate());
	current.emplace(generator->begin());
}

std::optional<std::string_view> completions_generator::next() {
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
			co_yield name;
	}
}