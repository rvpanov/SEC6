#include <gtest/gtest.h>
#include "Lexer.h"

TEST(LexerTest, FindCall) {
    auto tokens = Lexer::tokenize("strcpy(a, b);");
    EXPECT_EQ(Lexer::findFunctionCalls(tokens, "strcpy").size(), 1u);
    auto nonCalls = Lexer::tokenize("int strcpy = 10; strcpy; (a, b); strcpy + (a);");
    EXPECT_TRUE(Lexer::findFunctionCalls(nonCalls, "strcpy").empty());
}

TEST(LexerTest, IgnoreCommentAndString) {
    auto tokens = Lexer::tokenize("// strcpy(a,b);\n\"strcpy(a,b);\";");
    EXPECT_TRUE(Lexer::findFunctionCalls(tokens, "strcpy").empty());
}

TEST(LexerTest, IgnoreRawString) {
    auto tokens = Lexer::tokenize("R\"(Example: \"strcpy(a,b);\")\";\nstrcpy(a,b);");
    auto positions = Lexer::findFunctionCalls(tokens, "strcpy");
    ASSERT_EQ(positions.size(), 1u);
    EXPECT_EQ(tokens[positions[0]].line, 2);
}

TEST(LexerTest, TokenPosition) {
    auto tokens = Lexer::tokenize("\nstrcpy(a, b);");
    ASSERT_FALSE(tokens.empty());
    EXPECT_EQ(tokens[0].line, 2);
    EXPECT_EQ(tokens[0].column, 1);
}
