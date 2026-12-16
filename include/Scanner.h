#pragma once
#include <string>
#include <vector>
#include <sstream>
#include "Rule.h"
#include "Finding.h"
#include "Lexer.h"

struct ScanStats {
    int warnings = 0;
    int saferAlternatives = 0;
    int sizeNotices = 0;
};

class Scanner {
public:
    bool scanFile(const std::string& filename,
                  const std::string& reportFilename = "report.txt",
                  const std::vector<Rule>* rules = nullptr);
    bool scanDirectory(const std::string& directoryName,
                       const std::string& reportFilename = "report.txt",
                       const std::vector<Rule>* rules = nullptr);
    bool hasNumericSizeArgument(const std::string& code);

private:
    bool analyzeFile(const std::string& filename, const std::vector<Rule>& rules,
                     ScanStats& stats, std::ostringstream& report);
};
