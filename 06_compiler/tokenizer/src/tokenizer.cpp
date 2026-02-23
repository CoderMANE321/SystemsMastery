#include "tokenizer.hpp"

#include <cctype>
#include <stdexcept>

std::vector<Token> Tokenizer::tokenize(const std::string& input) const {
    std::vector<Token> out;

    for (std::size_t i = 0; i < input.size();) {
        const char c = input[i];
        if (std::isspace(static_cast<unsigned char>(c))) {
            ++i;
            continue;
        }

        if (std::isdigit(static_cast<unsigned char>(c))) {
            std::size_t start = i;
            while (i < input.size() && std::isdigit(static_cast<unsigned char>(input[i]))) ++i;
            out.push_back({TokenType::Number, input.substr(start, i - start)});
            continue;
        }

        switch (c) {
            case '+': out.push_back({TokenType::Plus, "+"}); break;
            case '-': out.push_back({TokenType::Minus, "-"}); break;
            case '*': out.push_back({TokenType::Star, "*"}); break;
            case '/': out.push_back({TokenType::Slash, "/"}); break;
            case '(': out.push_back({TokenType::LParen, "("}); break;
            case ')': out.push_back({TokenType::RParen, ")"}); break;
            default: throw std::runtime_error("unknown character");
        }
        ++i;
    }

    out.push_back({TokenType::End, ""});
    return out;
}
