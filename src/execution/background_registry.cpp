
#include <iostream>
#include <sys/wait.h>
#include <system_error>
#include <algorithm>
#include <iomanip>

#include "execution/background_registry.h"


int background_registry::add_job(pid_t pid, std::string_view command) {
	next_id++;

	background_job job = {
		next_id,
		pid,
		std::string(command),
		background_job::statuses::RUNNING
	};

	add(next_id, job);

	return next_id;
}

void background_registry::print_spawn(int id) const {
	auto it = registry.find(id);

	if (it == registry.end())
		return;

	std::cout << "[" << it->first << "] " << (it->second).pid << std::endl;
}

void background_registry::reap() {
	
	for (auto it = registry.begin(); it != registry.end();) {
		pid_t result = waitpid(it->second.pid, nullptr, WNOHANG);

		if (result == -1 && errno != ECHILD) {
			throw std::system_error(errno, std::generic_category(), "waitpid");
		}

		if (result > 0 || (result == -1 && errno == ECHILD)) {
			it = registry.erase(it);
			continue;
		}

		++it;
	}
}

void background_registry::print_all() const {
	auto job_ids = get_sorted_ids();

	for (size_t i = job_ids.size(); i > 0 ; i--) {
		print(job_ids[i - 1], i == job_ids.size());
	}
}

std::vector<int> background_registry::get_sorted_ids() const {
	std::vector<int> ids;
	ids.reserve(registry.size());

	for (const auto& [id, job] : registry)
		ids.push_back(id);

	std::ranges::sort(ids);

	return ids;
}

void background_registry::print(int id, bool most_recent) const {
	auto it = registry.find(id);

	if (it == registry.end())
		return;

	auto& job = it->second;

	std::string_view most_recent_marker = most_recent ? "+" : "";

	std::cout << "[" << job.id << "]" << most_recent_marker << "  " << std::left << std::setw(24) << job.status << job.command << std::endl;
}