#include "parser.hpp"
#include "tokenizer.hpp"

#include <cassert>

int main() {
    Tokenizer tz;
    Parser parser;

    assert(parser.evaluate(tz.tokenize("2+3*4")) == 14);
    assert(parser.evaluate(tz.tokenize("(2+3)*4")) == 20);
    assert(parser.evaluate(tz.tokenize("10-6/2")) == 7);
    return 0;
}
