#ifndef PROCESS_PIPELINE_H_
#define PROCESS_PIPELINE_H_

#include <vector>
#include <memory>

#include "posix/process_output.h"

using process_ptr = std::unique_ptr<process_output>;

class process_pipeline {
public:

	explicit process_pipeline(process_ptr initial_process,
		process_output::wait_mode mode) : mode(mode) {
		add_process(std::move(initial_process));
	}

	process_pipeline() = delete;
	~process_pipeline() = default;

	process_pipeline(const process_pipeline&) = delete;
	process_pipeline& operator=(const process_pipeline&) = delete;

	process_pipeline(process_pipeline&&) = delete;
	process_cprocess_pipelinehain& operator=(process_pipeline&&) = delete;

	void add_process(process_ptr next_process) { chain.push_back(std::move(next_process)); }

private:
	std::vector<std::unique_ptr<process_output>> chain;
	process_output::wait_mode mode;
};

#endif