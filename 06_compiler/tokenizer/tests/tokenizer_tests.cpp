#include "tokenizer.hpp"

#include <cassert>

int main() {
    Tokenizer tz;
    const auto tokens = tz.tokenize("12 + 3*(4-1)");

    assert(tokens[0].type == TokenType::Number && tokens[0].lexeme == "12");
    assert(tokens[1].type == TokenType::Plus);
    assert(tokens[2].type == TokenType::Number && tokens[2].lexeme == "3");
    assert(tokens.back().type == TokenType::End);
    return 0;
}
