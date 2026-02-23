#pragma once

#include "tokenizer.hpp"

#include <vector>

enum class OpCode {
    Push,
    Add,
    Sub,
    Mul,
    Div,
};

struct Instruction {
    OpCode op;
    int operand{0};
};

class BytecodeVM {
public:
    int run(const std::vector<Instruction>& program) const;
};

class BytecodeCompiler {
public:
    std::vector<Instruction> compile(const std::vector<Token>& tokens) const;
};
