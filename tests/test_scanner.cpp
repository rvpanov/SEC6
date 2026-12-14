#include <gtest/gtest.h>
#include "Scanner.h"
#include <fstream>
#include <filesystem>

TEST(ScannerTest, DangerousFunction) {
    std::ofstream("sec6_simple_source.cpp") << "strcpy(a,b);";
    Scanner scanner;
    EXPECT_TRUE(scanner.scanFile("sec6_simple_source.cpp", "sec6_simple_scan.txt"));
    auto findings = scanner.getFindings();
    EXPECT_EQ(findings.size(), 1u);
    std::filesystem::remove("sec6_simple_source.cpp");
    std::filesystem::remove("sec6_simple_scan.txt");
}

TEST(ScannerTest, NumericSize) {
    Scanner scanner;
    EXPECT_TRUE(scanner.hasNumericSizeArgument("fgets(buf, 10, stdin);"));
}

TEST(ScannerTest, SizeofArgument) {
    Scanner scanner;
    EXPECT_FALSE(scanner.hasNumericSizeArgument("fgets(buf, sizeof(buf), stdin);"));
}
