
#include "execution/scoped_execution_context.h"

scoped_execution_context::scoped_execution_context(external_command_runner::execution_mode mode) {
	prev_mode = external_command_runner::get_mode();
	external_command_runner::set_mode(mode);
}

scoped_execution_context::~scoped_execution_context() {
	external_command_runner::set_mode(prev_mode);
}