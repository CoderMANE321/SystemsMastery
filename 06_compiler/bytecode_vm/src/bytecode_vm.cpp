#include "bytecode_vm.hpp"

#include <stdexcept>

namespace {
int precedence(TokenType t) {
    if (t == TokenType::Star || t == TokenType::Slash) return 2;
    if (t == TokenType::Plus || t == TokenType::Minus) return 1;
    return 0;
}

OpCode to_opcode(TokenType t) {
    switch (t) {
        case TokenType::Plus: return OpCode::Add;
        case TokenType::Minus: return OpCode::Sub;
        case TokenType::Star: return OpCode::Mul;
        case TokenType::Slash: return OpCode::Div;
        default: throw std::runtime_error("invalid operator");
    }
}
} // namespace

int BytecodeVM::run(const std::vector<Instruction>& program) const {
    std::vector<int> stack;
    for (const auto& ins : program) {
        switch (ins.op) {
            case OpCode::Push:
                stack.push_back(ins.operand);
                break;
            case OpCode::Add: {
                int b = stack.back(); stack.pop_back();
                int a = stack.back(); stack.pop_back();
                stack.push_back(a + b);
                break;
            }
            case OpCode::Sub: {
                int b = stack.back(); stack.pop_back();
                int a = stack.back(); stack.pop_back();
                stack.push_back(a - b);
                break;
            }
            case OpCode::Mul: {
                int b = stack.back(); stack.pop_back();
                int a = stack.back(); stack.pop_back();
                stack.push_back(a * b);
                break;
            }
            case OpCode::Div: {
                int b = stack.back(); stack.pop_back();
                int a = stack.back(); stack.pop_back();
                stack.push_back(a / b);
                break;
            }
        }
    }

    if (stack.size() != 1) throw std::runtime_error("invalid stack state");
    return stack.back();
}

std::vector<Instruction> BytecodeCompiler::compile(const std::vector<Token>& tokens) const {
    std::vector<Instruction> out;
    std::vector<TokenType> ops;

    for (const auto& tok : tokens) {
        if (tok.type == TokenType::Number) {
            out.push_back({OpCode::Push, std::stoi(tok.lexeme)});
        } else if (tok.type == TokenType::LParen) {
            ops.push_back(tok.type);
        } else if (tok.type == TokenType::RParen) {
            while (!ops.empty() && ops.back() != TokenType::LParen) {
                out.push_back({to_opcode(ops.back())});
                ops.pop_back();
            }
            if (ops.empty()) throw std::runtime_error("mismatched parenthesis");
            ops.pop_back();
        } else if (tok.type == TokenType::Plus || tok.type == TokenType::Minus ||
                   tok.type == TokenType::Star || tok.type == TokenType::Slash) {
            while (!ops.empty() && precedence(ops.back()) >= precedence(tok.type)) {
                if (ops.back() == TokenType::LParen) break;
                out.push_back({to_opcode(ops.back())});
                ops.pop_back();
            }
            ops.push_back(tok.type);
        } else if (tok.type == TokenType::End) {
            break;
        }
    }

    while (!ops.empty()) {
        if (ops.back() == TokenType::LParen) throw std::runtime_error("mismatched parenthesis");
        out.push_back({to_opcode(ops.back())});
        ops.pop_back();
    }

    return out;
}
