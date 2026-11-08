#ifndef EXECUTION_CONTEXT_H_
#define EXECUTION_CONTEXT_H_

#include <sys/types.h>
#include <string>

struct execution_context {
	pid_t process_id;
	std::string source;
	bool is_background = false;
};

#endif