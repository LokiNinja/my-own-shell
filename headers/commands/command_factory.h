#ifndef COMMAND_FACTORY_H_
#define COMMAND_FACTORY_H_

#include <unordered_map>
#include <functional>
#include <memory>
#include <string_view>
#include <optional>

#include "utilities/singleton.h"

class command;

template <typename T = command, typename = std::enable_if_t<std::is_base_of_v<command, T>>>
using command_ptr = std::unique_ptr<T>;

using command_creator = std::function<command_ptr<>()>;

class command_factory : public singleton<command_factory> {
	friend class singleton<command_factory>;
private:
	std::unordered_map<std::string_view, command_creator> command_registry;

public:
	command_factory() = default;
	virtual ~command_factory() = default;

	command_factory(const command_factory&) = delete;
	command_factory& operator=(const command_factory&) = delete;

	command_factory(command_factory&&) = delete;
	command_factory& operator=(command_factory&&) = delete;

	std::optional<command_ptr<>> get(const std::string& command_name) const;

	void register_command(const std::string_view command_name, command_creator creator);
};

#endif