#include "Lexer.h"
#include <cctype>

std::vector<Token> Lexer::tokenize(const std::string& code) {
    std::vector<Token> tokens;

    std::size_t i = 0;
    int line = 1;
    int column = 1;

    auto advance = [&]() {
        if (code[i] == '\n') {
            line++;
            column = 1;
        } else {
            column++;
        }
        i++;
    };

    while (i < code.size()) {
        char current = code[i];

        if (std::isspace(static_cast<unsigned char>(current))) {
            advance();
            continue;
        }

        if (code.compare(i, 2, "//") == 0) {
            while (i < code.size() && code[i] != '\n') {
                advance();
            }
            continue;
        }

        if (code.compare(i, 2, "/*") == 0) {
            advance();
            advance();
            while (i < code.size() && code.compare(i, 2, "*/") != 0) {
                advance();
            }
            if (i < code.size()) {
                advance();
                advance();
            }
            continue;
        }

        Token token;
        token.line = line;
        token.column = column;
        std::size_t start = i;
        if (code.compare(i, 3, "R\"(") == 0) {
            std::size_t end = code.find(")\"", i + 3);
            if (end == std::string::npos) {
                end = code.size();
            } else {
                end += 2;
            }
            while (i < end) {
                advance();
            }
        }
        else if (current == '"' || current == '\'') {
            char quote = current;
            advance();
            while (i < code.size()) {
                if (code[i] == '\\') {
                    advance();
                    if (i < code.size()) {
                        advance();
                    }
                } else if (code[i] == quote) {
                    advance();
                    break;
                } else {
                    advance();
                }
            }
        }
        else if (std::isalpha(static_cast<unsigned char>(current)) || current == '_') {
            while (i < code.size() &&
                   (std::isalnum(static_cast<unsigned char>(code[i])) || code[i] == '_')) {
                advance();
            }
        }
        else if (std::isdigit(static_cast<unsigned char>(current)) ||
                 (current == '.' && i + 1 < code.size() &&
                  std::isdigit(static_cast<unsigned char>(code[i + 1])))) {
            while (i < code.size()) {
                char c = code[i];
                if (std::isalnum(static_cast<unsigned char>(c)) || c == '.' || c == '_' ||
                    (c == '\'' && i + 1 < code.size() &&
                     (std::isalnum(static_cast<unsigned char>(code[i + 1])) || code[i + 1] == '_'))) {
                    advance();
                } else if ((c == '+' || c == '-') && i > start &&
                           (code[i - 1] == 'e' || code[i - 1] == 'E' ||
                            code[i - 1] == 'p' || code[i - 1] == 'P')) {
                    advance();
                } else {
                    break;
                }
            }
        }
        else {
            advance();
        }

        token.value = code.substr(start, i - start);
        tokens.push_back(token);
    }

    return tokens;
}

std::vector<std::size_t> Lexer::findFunctionCalls(
    const std::vector<Token>& tokens, const std::string& functionName) {

    std::vector<std::size_t> positions;
    if (functionName.empty()) {
        return positions;
    }

    for (std::size_t i = 0; i + 1 < tokens.size(); i++) {
        if (tokens[i].value == functionName &&
            tokens[i + 1].value == "(") {
            positions.push_back(i);
        }
    }
    return positions;
}
