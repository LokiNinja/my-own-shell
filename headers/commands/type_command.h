#ifndef TYPE_COMMAND_H_
#define TYPE_COMMAND_H_

#include <string_view>
#include <string>

#include "command_names.h"
#include "command.h"

class type_command : public command {
public:

	void run(const std::vector<std::string>& arguments) override;

	inline static const std::string_view NAME = command_names::TYPE;

private:
	bool check_builtins(const std::string& arg) const;
	void check_path(const std::string& arg) const;
};

#endif