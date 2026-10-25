#ifndef TOKEN_H_
#define TOKEN_H_

#include <memory>

class token {

public:
	enum token_type {
		word,
		integer,
		redirect_truncate,
		redirect_append,
		run_background,
		whitespace
	};
	
	virtual ~token() = default;

	token(const token&) = delete;
	token& operator=(const token&) = delete;

	token(token&&) = delete;
	token& operator=(token&&) = delete;

	virtual token_type get_type() const = 0;

protected:
	token() = default;
};

using token_ptr = std::unique_ptr<token>;

#endif