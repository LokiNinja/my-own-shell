#ifndef TOKEN_H_
#define TOKEN_H_

#include <memory>
#include <utility>

using token_span = std::pair<size_t, size_t>;

class token {
public:
	enum class token_type {
		word,
		pipe,
		whitespace,
		literal
	};

	virtual ~token() = default;

	token(const token&) = delete;
	token& operator=(const token&) = delete;

	token(token&&) = delete;
	token& operator=(token&&) = delete;

	virtual token_type get_type() const = 0;

	void set_source_span(token_span span) { source_span = span;  }
	size_t get_start() const { return source_span.first;  }
	size_t get_end() const { return source_span.second;  }

protected:
	token_span source_span;

	token() = default;
};

using token_ptr = std::unique_ptr<token>;

#endif