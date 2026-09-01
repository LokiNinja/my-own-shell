#ifndef WORD_H_
#define WORD_H_

#include <string>

#include "typed_token.h"

class word : public typed_token<token::token_type::word> {
public:
	explicit word(const std::string& value) : value(value) {};
	
	word() = delete;
	~word() = default;

	word(const word&) = delete;
	word& operator=(const word&) = delete;

	word(word&&) = delete;
	word& operator=(word&&) = delete;

	const std::string& get_value() const { return value;  };

private:
	std::string value;
};

#endif