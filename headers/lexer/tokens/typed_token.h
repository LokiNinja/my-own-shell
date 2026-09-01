#ifndef TYPED_TOKEN_H
#define TYPED_TOKEN_H

#include "token.h"

template<token::token_type node_type_value>
class typed_token : public token {

public:
	static constexpr token::token_type TYPE = node_type_value;

	token::token_type get_type() const override final { return TYPE; };
};

#endif
