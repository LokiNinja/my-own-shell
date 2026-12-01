#ifndef VARIABLE_REGISTRY_H_
#define VARIABLE_REGISTRY_H_

#include <string>

#include "utilities/singleton.h"
#include "utilities/registry_base.h"

class variable_registry : public singleton<variable_registry>, public registry_base<std::string, std::string> {
	friend class singleton<variable_registry>;
public:
	variable_registry() = default;
	~variable_registry() = default;

	variable_registry(const variable_registry&) = delete;
	variable_registry& operator=(const variable_registry&) = delete;

	variable_registry(variable_registry&&) = delete;
	variable_registry& operator=(variable_registry&&) = delete;
};

#endif