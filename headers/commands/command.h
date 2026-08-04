#ifndef COMMAND_H_
#define COMMAND_H_

#include <vector>
#include <string>

class command {
public:
	virtual void run(const std::vector<std::string>& arguments) = 0;
};

#endif