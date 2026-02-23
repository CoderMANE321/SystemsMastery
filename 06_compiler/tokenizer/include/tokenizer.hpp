#pragma once

#include <string>
#include <vector>

enum class TokenType {
    Number,
    Plus,
    Minus,
    Star,
    Slash,
    LParen,
    RParen,
    End,
};

struct Token {
    TokenType type;
    std::string lexeme;
};

class Tokenizer {
public:
    std::vector<Token> tokenize(const std::string& input) const;
};
