
#include <iostream>
#include <sys/wait.h>
#include <system_error>
#include <algorithm>
#include <iomanip>

#include "execution/background_registry.h"


int background_registry::add_job(pid_t pid, std::string command) {
	next_id++;

	background_job job = {
		next_id,
		pid,
		command,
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

		if (it->second.status == background_job::statuses::DONE) {
			it = registry.erase(it);
			continue;
		}
		
		reap_running(it->second);
		
		++it;
	}
}

void background_registry::reap_running(background_job& job) {
	pid_t result = waitpid(job.pid, nullptr, WNOHANG);

	if (result == -1 && errno != ECHILD) {
		throw std::system_error(errno, std::generic_category(), "waitpid");
	}

	if (result > 0 || (result == -1 && errno == ECHILD)) {
		job.status = background_job::statuses::DONE;
	}
}

void background_registry::print_all() const {
	auto job_ids = get_sorted_ids();

	for (size_t i = 0; i < job_ids.size(); i++) {
		print(job_ids[i], i);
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

void background_registry::print(int id, int index) const {
	auto it = registry.find(id);

	if (it == registry.end())
		return;

	auto& job = it->second;

	std::string_view marker = " ";

	if (index + 1 == registry.size())
		marker = "+";
	if (index + 2 == registry.size())
		marker = "-";

	std::cout << "[" << job.id << "]" << marker << " " << std::left << std::setw(24) << job.status << job.command << std::endl;
}