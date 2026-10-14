#ifndef COMPLETION_REGISTRY_H_
#define COMPLETION_REGISTRY_H_

#include <unordered_map>
#include <string>
#include <optional>
#include <string_view>

#include "utilities/singleton.h"

class completion_registry : public singleton<completion_registry> {
	friend class singleton<completion_registry>;
public:
	completion_registry() = default;
	~completion_registry() = default;

	completion_registry(const completion_registry&) = delete;
	completion_registry& operator=(const completion_registry&) = delete;

	completion_registry(completion_registry&&) = delete;
	completion_registry& operator=(completion_registry&&) = delete;

	std::optional<std::string_view> get(std::string_view completion_alias) const;

	void register_completion(const std::string& completion_alias, const std::string& script);
	void remove_completion(const std::string& completion_alias);

private:
	std::unordered_map<std::string, std::string> completions;
};

#endif