#include <gtest/gtest.h>
#include "Scanner.h"
#include <fstream>
#include <filesystem>
#include <sstream>

TEST(ScannerTest, DangerousFunction) {
    std::ofstream("sec6_simple_source.cpp") << "strcpy(a,b);";

    Scanner scanner;
    EXPECT_TRUE(scanner.scanFile("sec6_simple_source.cpp",
                                 "sec6_simple_scan.txt"));

    std::ifstream file("sec6_simple_scan.txt");
    std::ostringstream content;
    content << file.rdbuf();
    file.close();

    EXPECT_NE(content.str().find("Unsafe function strcpy"),
              std::string::npos);

    EXPECT_NE(content.str().find("Warnings found: 1\n"),
              std::string::npos);

    std::filesystem::remove("sec6_simple_source.cpp");
    std::filesystem::remove("sec6_simple_scan.txt");
}
