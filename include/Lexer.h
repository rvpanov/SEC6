#pragma once

#include <string>
#include <vector>
#include <cstddef>
#include "Token.h"

class Lexer {
public:
    static std::vector<Token> tokenize(const std::string& code);

    static std::vector<std::size_t> findFunctionCalls(
        const std::vector<Token>& tokens,
        const std::string& functionName
    );

};
