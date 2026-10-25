#ifndef SCOPED_EXECUTION_CONTEXT_H_
#define SCOPED_EXECUTION_CONTEXT_H_

#include "execution/external_command_runner.h"

class scoped_execution_context {
public:

	explicit scoped_execution_context(external_command_runner::execution_mode mode);

	scoped_execution_context() = delete;
	~scoped_execution_context() noexcept;

	scoped_execution_context& operator=(const scoped_execution_context&) = delete;
	scoped_execution_context(const scoped_execution_context&) = delete;

	scoped_execution_context(scoped_execution_context&&) = delete;
	scoped_execution_context& operator=(scoped_execution_context&&) = delete;

private:
	external_command_runner::execution_mode prev_mode;
};

#endif
