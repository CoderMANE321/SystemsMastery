#pragma once

#include "tokenizer.hpp"

#include <vector>

class Parser {
public:
    int evaluate(const std::vector<Token>& tokens) const;

private:
    int parse_expression(std::size_t& i, const std::vector<Token>& t) const;
    int parse_term(std::size_t& i, const std::vector<Token>& t) const;
    int parse_factor(std::size_t& i, const std::vector<Token>& t) const;
};
