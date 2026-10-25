#ifndef BACKGROUND_REGISTRY_H_
#define BACKGROUND_REGISTRY_H_

#include <sys/types.h>
#include <vector>

#include "utilities/singleton.h"
#include "utilities/registry_base.h"

class background_registry : public singleton<background_registry>, public registry_base<int, pid_t> {
	friend class singleton<background_registry>;
public:
	background_registry() = default;
	~background_registry() = default;

	background_registry(const background_registry&) = delete;
	background_registry& operator=(const background_registry&) = delete;

	background_registry(background_registry&&) = delete;
	background_registry& operator=(background_registry&&) = delete;

	int add_job(pid_t process_id);
	void print(int id) const;
	void print_all() const;
	void reap();

protected:
	using registry_base<int, pid_t>::add;
	using registry_base<int, pid_t>::remove;

private:
	int next_id = 0;

	std::vector<int> get_sorted_ids() const;
};

#endif