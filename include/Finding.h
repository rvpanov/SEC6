#pragma once
#include <string>

struct Finding {
    std::string id;
    std::string vulnerable;
    std::string severity;
    std::string cwe;
    std::string recommendation;
    std::string problem;
    std::string file;
    int line = 0;
    int column = 0;
    std::string context;
};