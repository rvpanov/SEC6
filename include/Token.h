#pragma once

#include <string>
#include <cstddef>

enum class TokenType {
    Identifier,
    Number,
    StringLiteral,
    CharLiteral,
    Operator,
    Punctuation,
    Unknown
};

struct Token {
    TokenType type = TokenType::Unknown;
    std::string value;
    int line = 0;
    int column = 0;
    std::size_t position = 0;
};
