#include "custom_string.hpp"

#include <cassert>
#include <string>

int main() {
    CustomString s("hello");
    s.append(" world");

    assert(std::string(s.c_str()) == "hello world");
    assert(s.size() == 11);
    assert(s.at(0) == 'h');

    CustomString copy = s;
    assert(std::string(copy.c_str()) == "hello world");

    bool threw = false;
    try {
        (void)s.at(99);
    } catch (...) {
        threw = true;
    }
    assert(threw);
    return 0;
}
