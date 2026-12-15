#ifndef VARIABLE_REGISTRY_H_
#define VARIABLE_REGISTRY_H_

#include <string>
#include <regex>

#include "utilities/singleton.h"
#include "utilities/registry_base.h"

class variable_registry :
	public singleton<variable_registry>,
	public registry_base<std::string, std::string> {
	friend class singleton<variable_registry>;
public:
	variable_registry() = default;
	~variable_registry() = default;

	variable_registry(const variable_registry&) = delete;
	variable_registry& operator=(const variable_registry&) = delete;

	variable_registry(variable_registry&&) = delete;
	variable_registry& operator=(variable_registry&&) = delete;

	void add_variable(const std::string& name, const std::string& value);
	bool is_valid_name(const std::string& name) const;

protected:
	using registry_base<std::string, std::string>::add;

private:
	static inline const std::regex VARIABLE_REGEX{ "^[a-zA-Z_][a-zA-Z0-9_]*$" };
};

#endif