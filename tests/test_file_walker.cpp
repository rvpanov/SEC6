#include <gtest/gtest.h>
#include "FileWalker.h"

TEST(FileWalkerTest, SourceExtension) {
    EXPECT_TRUE(FileWalker::isSource("main.cpp"));
    EXPECT_FALSE(FileWalker::isSource("notes.txt"));
}
