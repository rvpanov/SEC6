#pragma once
#include <string>
#include <vector>

struct CommandLineOptions {
    std::string path;
    std::string reportFilename = "report.txt";
    std::string rulesFile = "rules/default_rules.json";
};

class CommandLineParser {
public:

    static CommandLineOptions parse(const std::vector<std::string>& args);
};
