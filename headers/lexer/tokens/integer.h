#ifndef INTEGER_H_
#define INTEGER_H_

#include "typed_token.h"

class integer : public typed_token<token::token_type::integer> {
public:
	explicit integer(int value) : value(value) {}

	integer() = delete;
	~integer() = default;

	integer(const integer& value) = delete;
	integer& operator=(const integer& value) = delete;

	integer(integer&& value) = delete;
	integer& operator=(integer&& value) = delete;

	const int& get_value() const { return value;  }

private:
	const int value;
};

#endif