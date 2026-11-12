
#include <iostream>
#include <sys/wait.h>
#include <system_error>
#include <algorithm>
#include <iomanip>

#include "execution/background_registry.h"


background_job background_registry::add_job(pid_t pid, std::string command) {
	next_id++;

	background_job job = {
		next_id,
		pid,
		command,
		background_job::statuses::RUNNING,
		std::chrono::steady_clock::now()
	};

	add(next_id, job);

	return job;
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

void background_registry::print(std::function<bool(const background_job&)> filter) const {
	auto job_ids = get_sorted_ids();

	for (size_t i = 0; i < job_ids.size(); i++) {
		const auto& job = registry.at(job_ids[i]);
		if (filter(job)) {
			print(job, i);
		}
	}
}

std::vector<int> background_registry::get_sorted_ids() const {
	std::vector<int> ids;
	ids.reserve(registry.size());

	for (const auto& [id, job] : registry)
		ids.push_back(id);

	std::ranges::sort(ids, [this](int lhs, int rhs) {
		return registry.at(lhs).started_at < registry.at(rhs).started_at;
	});

	return ids;
}

void background_registry::print(const background_job& job, int index) const {

	std::string_view marker = " ";

	if (index + 1 == registry.size())
		marker = "+";
	if (index + 2 == registry.size())
		marker = "-";

	std::cout << "[" << job.id << "]" << marker << " " << std::left << std::setw(24) << job.status << job.command << std::endl;
}