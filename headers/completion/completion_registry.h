#ifndef COMPLETION_REGISTRY_H_
#define COMPLETION_REGISTRY_H_

#include <unordered_map>
#include <string>
#include <optional>
#include <string_view>

#include "utilities/singleton.h"
#include "utilities/registry_base.h"
#include "utilities/string_utilities.h"

class completion_registry :
	public singleton<completion_registry>,
	public registry_base<std::string, std::string, string_utilities::string_view_hasher, std::equal_to<>> {
	friend class singleton<completion_registry>;
public:
	completion_registry() = default;
	~completion_registry() = default;

	completion_registry(const completion_registry&) = delete;
	completion_registry& operator=(const completion_registry&) = delete;

	completion_registry(completion_registry&&) = delete;
	completion_registry& operator=(completion_registry&&) = delete;
};

#endif