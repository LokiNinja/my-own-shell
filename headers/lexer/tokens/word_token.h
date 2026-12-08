#ifndef WORD_TOKEN_H_
#define WORD_TOKEN_H_

#include <string>
#include <variant>
#include <vector>
#include <algorithm>

#include "typed_token.h"
#include "word.h"

class word_token :
	public typed_token<token::token_type::word> {
public:	
	word_token() = default;
	~word_token() = default;

	word_token(const word_token&) = delete;
	word_token& operator=(const word_token&) = delete;

	word_token(word_token&&) = delete;
	word_token& operator=(word_token&&) = delete;

	const word& get_word() const { return segments;  };
	
	void add_segment(const segment& new_segment) {
		segments.push_back(new_segment);
	}
	
	bool is_integer() const {
		if (segments.size() != 1)
			return false;

		if (const auto* text = std::get_if<text_segment>(&segments[0])) {
			return !text->value.empty()
				&& std::ranges::all_of(text->value, [](unsigned char c) {
				return std::isdigit(c);
					});
		}

		return false;
	}

private:
	word segments;
};

#endif