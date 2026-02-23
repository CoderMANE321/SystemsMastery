#include "b_tree.hpp"

#include <cassert>

int main() {
    BTree tree(2);
    for (int i = 1; i <= 100; ++i) tree.insert(i);

    assert(tree.contains(1));
    assert(tree.contains(57));
    assert(tree.contains(100));
    assert(!tree.contains(0));
    assert(!tree.contains(101));
    return 0;
}
