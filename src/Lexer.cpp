#include "Lexer.h"
#include <cctype>
#include <unordered_set>

std::vector<Token> Lexer::tokenize(const std::string& code) {
    std::vector<Token> tokens;

    static const std::unordered_set<std::string> doubleOperators = {
        "==", "!=", "<=", ">=", "++", "--", "+=", "-=", "*=", "/=",
        "%=", "&&", "||", "<<", ">>", "->", "::", "&=", "|=", "^=",
        ".*", "##"
    };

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
        token.position = i;
        std::size_t start = i;


        std::size_t rawPrefixLength = 0;
        for (const std::string prefix : {"u8R\"", "uR\"", "UR\"", "LR\"", "R\""}) {
            if (code.compare(i, prefix.size(), prefix) == 0) {
                rawPrefixLength = prefix.size();
                break;
            }
        }

        std::size_t quoteOffset = std::string::npos;
        for (const std::string prefix : {"u8", "u", "U", "L", ""}) {
            std::size_t q = i + prefix.size();
            if (q < code.size() && code.compare(i, prefix.size(), prefix) == 0 &&
                (code[q] == '"' || code[q] == '\'')) {
                quoteOffset = q;
                break;
            }
        }

        if (rawPrefixLength > 0) {
            std::size_t delimiterStart = i + rawPrefixLength;
            std::size_t openParen = delimiterStart;
            while (openParen < code.size() &&
                   openParen - delimiterStart <= 16 && code[openParen] != '(') {
                unsigned char c = static_cast<unsigned char>(code[openParen]);
                if (std::isspace(c) || c < 32 || c == ')' || c == '\\') {
                    break;
                }
                openParen++;
            }

            std::size_t end = code.size();
            if (openParen < code.size() && code[openParen] == '(' &&
                openParen - delimiterStart <= 16) {
                std::string delimiter = code.substr(delimiterStart, openParen - delimiterStart);
                std::string closing = ")" + delimiter + "\"";
                std::size_t closingPosition = code.find(closing, openParen + 1);
                if (closingPosition != std::string::npos) {
                    end = closingPosition + closing.size();
                }
            }
            while (i < end) {
                advance();
            }
            token.type = TokenType::StringLiteral;
        }
        else if (quoteOffset != std::string::npos) {
            char quote = code[quoteOffset];
            while (i <= quoteOffset) {
                advance();
            }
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
            token.type = quote == '"' ? TokenType::StringLiteral : TokenType::CharLiteral;
        }
        else if (std::isalpha(static_cast<unsigned char>(current)) || current == '_') {
            while (i < code.size() &&
                   (std::isalnum(static_cast<unsigned char>(code[i])) || code[i] == '_')) {
                advance();
            }
            token.type = TokenType::Identifier;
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
            token.type = TokenType::Number;
        }
        else if (std::string("()[]{};,").find(current) != std::string::npos) {
            token.type = TokenType::Punctuation;
            advance();
        }
        else if (code.compare(i, 3, "<<=") == 0 ||
                 code.compare(i, 3, ">>=") == 0 ||
                 code.compare(i, 3, "->*") == 0 ||
                 code.compare(i, 3, "...") == 0) {
            token.type = TokenType::Operator;
            advance();
            advance();
            advance();
        }
        else if (doubleOperators.count(code.substr(i, 2))) {
            token.type = TokenType::Operator;
            advance();
            advance();
        }
        else if (std::string("+-*/%=!<>&|^~?:.#").find(current) != std::string::npos) {
            token.type = TokenType::Operator;
            advance();
        }
        else {
            token.type = TokenType::Unknown;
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
        if (tokens[i].type == TokenType::Identifier &&
            tokens[i].value == functionName &&
            tokens[i + 1].type == TokenType::Punctuation &&
            tokens[i + 1].value == "(") {
            positions.push_back(i);
        }
    }
    return positions;
}
