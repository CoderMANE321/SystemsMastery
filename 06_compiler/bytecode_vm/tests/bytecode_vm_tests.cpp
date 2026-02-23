#include "bytecode_vm.hpp"
#include "tokenizer.hpp"

#include <cassert>

int main() {
    Tokenizer tz;
    BytecodeCompiler compiler;
    BytecodeVM vm;

    const auto program = compiler.compile(tz.tokenize("2 + 3 * (4 + 1)"));
    assert(vm.run(program) == 17);
    return 0;
}
