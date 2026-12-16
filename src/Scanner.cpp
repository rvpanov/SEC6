#include "Scanner.h"
#include "RuleRepository.h"
#include "Reporter.h"
#include "FileWalker.h"
#include <algorithm>
#include <cstddef>
#include <exception>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>

namespace fs = std::filesystem;

bool Scanner::scanFile(const std::string& filename, const std::string& reportFilename,
                        const std::vector<Rule>* rules) {
    findings.clear();
    try {
        if (FileWalker::sameFile(filename, reportFilename)) {
            std::cerr << "Error: source and report files must be different!\n";
            return false;
        }
        std::vector<Rule> defaults;
        if (!rules) {
            defaults = RuleRepository::loadFromFile("rules/default_rules.json");
            rules = &defaults;
        }
        ScanStats localStats;
        std::ostringstream report;
        if (!analyzeFile(filename, *rules, localStats, report)) return false;
        bool ok = Reporter::writeText(reportFilename, report.str());
        if (!ok) return false;
        std::cout << report.str() << "Report saved to " << reportFilename << '\n';
        return true;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return false;
    }
}

bool Scanner::scanDirectory(const std::string& directoryName, const std::string& reportFilename,
                            const std::vector<Rule>* rules) {
    findings.clear();
    try {
        const auto files = FileWalker::collect(directoryName);
        if (files.empty()) {
            std::cerr << "Error: no source files found!\n";
            return false;
        }
        for (const auto& path : files) {
            if (FileWalker::sameFile(path, reportFilename)) {
                std::cerr << "Error: report cannot overwrite a source file!\n";
                return false;
            }
        }
        std::vector<Rule> defaults;
        if (!rules) {
            defaults = RuleRepository::loadFromFile("rules/default_rules.json");
            rules = &defaults;
        }
        ScanStats total;
        std::ostringstream report;
        for (const auto& path : files) {
            ScanStats stats;
            if (!analyzeFile(path.string(), *rules, stats, report)) {
                report << "Error: cannot analyze file: "
                    << path.string() << '\n';
                continue;
            }
            total.warnings += stats.warnings;
            total.saferAlternatives += stats.saferAlternatives;
            total.sizeNotices += stats.sizeNotices;
            report << '\n';
        }
        report << "Directory scan completed.\nFiles scanned: " << files.size()
               << "\nTotal warnings: " << total.warnings
               << "\nTotal safer alternatives: " << total.saferAlternatives
               << "\nTotal size notices: " << total.sizeNotices << '\n';
        bool ok = Reporter::writeText(reportFilename, report.str());
        if (!ok) return false;
        std::cout << report.str() << "Report saved to " << reportFilename << '\n';
        return true;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return false;
    }
}

bool Scanner::analyzeFile(const std::string& filename, const std::vector<Rule>& rules,
                          ScanStats& stats, std::ostringstream& report) {
    std::ifstream file(filename);
    if (!file) {
        std::cerr << "Error: cannot open file: " << filename << '\n';
        return false;
    }
    std::vector<std::string> sourceLines;
    std::string originalCode, line;
    while (std::getline(file, line)) {
        sourceLines.push_back(line);
        originalCode += line;
        originalCode += '\n';
    }
    if (file.bad()) {
        std::cerr << "Error: failed to read source file: " << filename << '\n';
        return false;
    }

    const auto tokens = Lexer::tokenize(originalCode);
    report << "SEC6 - Security Analysis Report\nScanning file: " << filename << "\n\n";
    std::size_t firstFinding = findings.size();

    auto addFinding = [&](const Token& token, const std::string& ruleId,
                          const std::string& severity, const std::string& cwe,
                          const std::string& message, const std::string& recommendation) {
        Finding finding;
        finding.ruleId = ruleId;
        finding.functionName = token.value;
        finding.severity = severity;
        finding.cwe = cwe;
        finding.file = filename;
        finding.line = token.line;
        finding.column = token.column;
        finding.context = sourceLines.at(static_cast<std::size_t>(token.line - 1));
        finding.message = message;
        finding.safeAlternative = recommendation;
        findings.push_back(finding);
        ++stats.warnings;
    };

    for (const Rule& rule : rules) {
        for (std::size_t index : Lexer::findFunctionCalls(tokens, rule.vulnerable)) {
            addFinding(tokens[index], rule.id, rule.severity, rule.cwe,
                       rule.message, rule.safeAlternative);
        }
    }

    for (const std::string functionName : {"snprintf", "fgets", "vsnprintf"}) {
        for (std::size_t index : Lexer::findFunctionCalls(tokens, functionName)) {
            const Token& token = tokens[index];
            ++stats.saferAlternatives;
            report << "[INFO] Line " << token.line << ", Column " << token.column
                   << ": Safer alternative " << functionName << " detected\n\n";
            std::string call = sourceLines.at(token.line - 1).substr(token.column - 1);
            call = call.substr(0, call.find(';'));
            if (!hasNumericSizeArgument(call)) continue;

            ++stats.sizeNotices;
            report << "[NOTICE] Line " << token.line << ", Column " << token.column
                   << ": " << functionName << " uses a numeric size argument.\n"
                   << "Recommendation: Verify that the size does not exceed the buffer capacity.\n"
                   << "Use sizeof(buffer) when buffer is a character array; otherwise use the known capacity.\n\n";
        }
    }

    std::sort(findings.begin() + firstFinding, findings.end(),
        [](const Finding& a, const Finding& b) {
            return a.line < b.line || (a.line == b.line && a.column < b.column);
        });
    for (std::size_t i = firstFinding; i < findings.size(); ++i)
        Reporter::warning(report, findings[i]);
    report << "Scan completed.\n"
       << "Warnings found: " << stats.warnings << '\n'
       << "Safer alternatives found: " << stats.saferAlternatives << '\n'
       << "Size notices: " << stats.sizeNotices << '\n';

return true;
}

bool Scanner::hasNumericSizeArgument(const std::string& code) {
    std::size_t openParen = code.find('(');
    if (openParen == std::string::npos) return false;

    std::size_t comma = code.find(',', openParen + 1);
    if (comma == std::string::npos) return false;

    std::size_t comma2 = code.find(',', comma + 1);
    if (comma2 == std::string::npos) return false;

    std::string sizeArg = code.substr(comma + 1, comma2 - comma - 1);
    std::size_t start = sizeArg.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return false;

    return std::isdigit(static_cast<unsigned char>(sizeArg[start]));
}

const std::vector<Finding>& Scanner::getFindings() const {
    return findings;
}
