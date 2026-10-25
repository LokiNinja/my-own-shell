
#include <iostream>
#include <sys/wait.h>
#include <system_error>
#include <algorithm>

#include "execution/background_registry.h"


int background_registry::add_job(pid_t process_id) {
	next_id++;
	add(next_id, process_id);
	return next_id;
}

void background_registry::print(int id) const {
	auto it = registry.find(id);

	if (it == registry.end())
		return;

	std::cout << "[" << it->first << "] " << it->second << std::endl;
}

void background_registry::reap() {
	
	for (auto it = registry.begin(); it != registry.end();) {
		pid_t success = waitpid(it->second, nullptr, WNOHANG);

		if (success == -1 && errno != ECHILD) {
			throw std::system_error(errno, std::generic_category(), "waitpid");
		}

		it = registry.erase(it);
	}
}

void background_registry::print_all() const {
	auto job_ids = get_sorted_ids();

	for (auto id : job_ids) {
		print(id);
	}
}

std::vector<int> background_registry::get_sorted_ids() const {
	std::vector<int> ids;
	ids.reserve(registry.size());

	for (const auto& [id, pid] : registry)
		ids.push_back(id);

	std::ranges::sort(ids);

	return ids;
}