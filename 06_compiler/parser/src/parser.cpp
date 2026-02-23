#include "parser.hpp"

#include <stdexcept>

int Parser::parse_factor(std::size_t& i, const std::vector<Token>& t) const {
    if (t[i].type == TokenType::Number) {
        return std::stoi(t[i++].lexeme);
    }
    if (t[i].type == TokenType::LParen) {
        ++i;
        int v = parse_expression(i, t);
        if (t[i].type != TokenType::RParen) throw std::runtime_error("missing )");
        ++i;
        return v;
    }
    throw std::runtime_error("bad factor");
}

int Parser::parse_term(std::size_t& i, const std::vector<Token>& t) const {
    int value = parse_factor(i, t);
    while (t[i].type == TokenType::Star || t[i].type == TokenType::Slash) {
        const auto op = t[i++].type;
        int rhs = parse_factor(i, t);
        if (op == TokenType::Star) value *= rhs;
        else value /= rhs;
    }
    return value;
}

int Parser::parse_expression(std::size_t& i, const std::vector<Token>& t) const {
    int value = parse_term(i, t);
    while (t[i].type == TokenType::Plus || t[i].type == TokenType::Minus) {
        const auto op = t[i++].type;
        int rhs = parse_term(i, t);
        if (op == TokenType::Plus) value += rhs;
        else value -= rhs;
    }
    return value;
}

int Parser::evaluate(const std::vector<Token>& tokens) const {
    std::size_t i = 0;
    int value = parse_expression(i, tokens);
    if (tokens[i].type != TokenType::End) throw std::runtime_error("trailing tokens");
    return value;
}
