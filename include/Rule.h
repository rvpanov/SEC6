#pragma once
#include <string>

struct Rule {
    std::string id;
    std::string vulnerable;
    std::string severity;
    std::string cwe;
    std::string recommendation;
    std::string problem;
};