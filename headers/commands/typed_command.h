#ifndef TYPED_COMMAND_H_
#define TYPED_COMMAND_H_

#include "command.h"
#include "../utilities/string_utilities.h"

template<string_utilities::fixed_string command_name>
class typed_command : public command {

public:
	static constexpr std::string_view NAME = command_name;

	std::string_view get_name() const override final { return NAME;  }

};

#endif