#include <gtest/gtest.h>
#include "Reporter.h"
#include <fstream>
#include <filesystem>

TEST(ReporterTest, WriteText) {
    EXPECT_TRUE(Reporter::writeText("sec6_simple_report.txt", "Hello"));
    std::ifstream file("sec6_simple_report.txt");
    std::string text;
    std::getline(file, text);
    EXPECT_EQ(text, "Hello");
    file.close();
    std::filesystem::remove("sec6_simple_report.txt");
}
