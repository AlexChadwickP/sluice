//
// Created by Alex Chadwick on 23/12/2026.
//
#pragma once
#include <string>
#include <vector>

namespace sluice {
    enum class TokenKind {
        Word,
        Number,
        Operator,
        Pipe,
        Comma,
        String
    };

    struct Token {
        TokenKind kind;
        std::string text;
    };

    std::vector<Token> tokenize(const std::string_view& query);
}  // namespace sluice
