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

	struct statuses {
		static constexpr std::string_view RUNNING = "Running";
		static constexpr std::string_view DONE = "Done";
	};
};

using job_filter = std::function<bool(const background_job&)>;
using job_comparator = std::function<bool(int, int)>;

class background_registry : public singleton<background_registry>, public registry_base<int, background_job> {
	friend class singleton<background_registry>;
private:
	static bool default_filter(const background_job&) {
		return true;
	}

public:
	background_registry() = default;
	~background_registry() = default;

	background_registry(const background_registry&) = delete;
	background_registry& operator=(const background_registry&) = delete;

	background_registry(background_registry&&) = delete;
	background_registry& operator=(background_registry&&) = delete;

	background_job add_job(pid_t pid, std::string command);
	void update(job_filter filter = default_filter);

protected:
	using registry_base<int, background_job>::add;
	using registry_base<int, background_job>::remove;

private:
	std::vector<int> get_sorted_ids() const;
	void print(const background_job&, int index) const;
	int get_next_id() const;
	void print(job_filter filter = default_filter) const;
	void reap();
	void flush();
};

#endif