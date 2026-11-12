#ifndef BACKGROUND_REGISTRY_H_
#define BACKGROUND_REGISTRY_H_

#include <sys/types.h>
#include <vector>
#include <string>
#include <string_view>
#include <chrono>
#include <functional>

#include "utilities/singleton.h"
#include "utilities/registry_base.h"

struct background_job {
	int id;
	pid_t pid;
	std::string command;
	std::string_view status;
	std::chrono::time_point<std::chrono::steady_clock> started_at;

	struct statuses {
		static constexpr std::string_view RUNNING = "Running";
		static constexpr std::string_view DONE = "Done";
	};
};

class background_registry : public singleton<background_registry>, public registry_base<int, background_job> {
	friend class singleton<background_registry>;
public:
	background_registry() = default;
	~background_registry() = default;

	background_registry(const background_registry&) = delete;
	background_registry& operator=(const background_registry&) = delete;

	background_registry(background_registry&&) = delete;
	background_registry& operator=(background_registry&&) = delete;

	background_job add_job(pid_t pid, std::string command);
	void print(std::function<bool(const background_job&)> filter = [](const background_job&) { return true;  }) const;
	void reap();

protected:
	using registry_base<int, background_job>::add;
	using registry_base<int, background_job>::remove;

private:
	int next_id = 0;

	std::vector<int> get_sorted_ids() const;
	void print(const background_job&, int index) const;
	void reap_running(background_job& job);
};

#endif