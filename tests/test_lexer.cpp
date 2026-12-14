#include <gtest/gtest.h>
#include "Lexer.h"

TEST(LexerTest, FindCall) {
    auto tokens = Lexer::tokenize("strcpy(a, b);");
    EXPECT_EQ(Lexer::findFunctionCalls(tokens, "strcpy").size(), 1u);
}

TEST(LexerTest, IgnoreCommentAndString) {
    auto tokens = Lexer::tokenize("// strcpy(a,b);\n\"strcpy(a,b);\";");
    EXPECT_TRUE(Lexer::findFunctionCalls(tokens, "strcpy").empty());
}

TEST(LexerTest, TokenPosition) {
    auto tokens = Lexer::tokenize("\nstrcpy(a, b);");
    ASSERT_FALSE(tokens.empty());
    EXPECT_EQ(tokens[0].line, 2);
    EXPECT_EQ(tokens[0].column, 1);
}
