
#include <iostream>
#include <sys/wait.h>
#include <system_error>
#include <algorithm>
#include <iomanip>
#include <ranges>

#include "execution/background_registry.h"


background_job background_registry::add_job(pid_t pid, std::string command) {

	int next_id = get_next_id();

	background_job job = {
		next_id,
		pid,
		command,
		background_job::statuses::RUNNING
	};

	add(next_id, job);

	return job;
}

void background_registry::reap() {

	for (auto it = registry.begin(); it != registry.end(); it++) {

		auto& job = it->second;
		
		pid_t result = ::waitpid(job.pid, nullptr, WNOHANG);

		if (result == -1 && errno != ECHILD) {
			throw std::system_error(errno, std::generic_category(), "waitpid");
		}

		if (result > 0 || (result == -1 && errno == ECHILD)) {
			job.status = background_job::statuses::DONE;
		}
	}
}

void background_registry::print(job_filter filter) const {
	auto job_ids = get_sorted_ids();

	for (size_t i = 0; i < job_ids.size(); i++) {
		const auto& job = registry.at(job_ids[i]);
		if (filter(job)) {
			print(job, i);
		}
	}
}

void background_registry::update(job_filter filter) {
	reap();
	print(filter);
	flush();
}

void background_registry::flush() {

	for (auto it = registry.begin(); it != registry.end();) {
		
		if (it->second.status == background_job::statuses::DONE) {
			it = registry.erase(it);
			continue;
		}

		it++;
	}
}

std::vector<int> background_registry::get_sorted_ids() const {

	auto ids = registry | std::views::keys | std::ranges::to<std::vector<int>>();

	std::ranges::sort(ids, std::less<>{});

	return ids;
}

int background_registry::get_next_id() const {
	if (registry.size() == 0)
		return 1;
	
	auto ids = get_sorted_ids();

	return ids.back() + 1;
}

void background_registry::print(const background_job& job, int index) const {

	std::string_view marker = " ";

	if (index + 1 == registry.size())
		marker = "+";
	if (index + 2 == registry.size())
		marker = "-";

	std::cout << "[" << job.id << "]" << marker << " " << std::left << std::setw(24) << job.status << job.command << std::endl;
}