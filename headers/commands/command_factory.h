#ifndef COMMAND_FACTORY_H_
#define COMMAND_FACTORY_H_

#include <unordered_map>
#include <functional>
#include <memory>
#include <string_view>
#include <optional>

#include "utilities/singleton.h"
#include "utilities/registry_base.h"
#include "command.h"

using command_creator = std::function<command_ptr()>;

class command_factory :
	public singleton<command_factory>,
	public registry_base<std::string_view, command_creator> {
	friend class singleton<command_factory>;
public:
	command_factory() = default;
	~command_factory() = default;

	command_factory(const command_factory&) = delete;
	command_factory& operator=(const command_factory&) = delete;

	command_factory(command_factory&&) = delete;
	command_factory& operator=(command_factory&&) = delete;

	command_ptr get_command(std::string_view command_name) const;
	std::vector<std::string_view> get_command_names() const;

	static constexpr std::string_view EXIT = "exit";

protected:
	using registry_base<std::string_view, command_creator>::get;
};

#endif