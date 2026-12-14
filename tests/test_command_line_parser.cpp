#include <gtest/gtest.h>
#include "CommandLineParser.h"

TEST(CommandLineParserTest, ParseArguments) {
    auto options = CommandLineParser::parse({"examples", "out.txt"});
    EXPECT_EQ(options.path, "examples");
    EXPECT_EQ(options.reportFilename, "out.txt");
}
