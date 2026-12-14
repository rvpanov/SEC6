#include <iostream>
#include <exception>
#include <vector>
#include <string>
#include <filesystem>
#include "Scanner.h"
#include "FileWalker.h"
#include "CommandLineParser.h"
#include "RuleRepository.h"

int main(int argc, char* argv[]) {
    CommandLineOptions options;
    try {
        options = CommandLineParser::parse(std::vector<std::string>(argv + 1, argv + argc));
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    namespace fs = std::filesystem;
    const auto& path = options.path;
    const auto& reportFilename = options.reportFilename;
    const auto& rulesFile = options.rulesFile;

    Scanner scanner;
    bool success = false;

    try {
        if (FileWalker::sameFile(rulesFile, reportFilename)) {
            std::cerr << "Error: report cannot overwrite rules file!" << std::endl;
            return 1;
        }
        auto rules = RuleRepository::loadFromFile(rulesFile);
        std::cout << "Loaded " << rules.size() << " rules from " << rulesFile << std::endl;

        if (fs::is_directory(path)) {
            success = scanner.scanDirectory(path, reportFilename, &rules);
        } else {
            success = scanner.scanFile(path, reportFilename, false, &rules);
        }
    }
    catch (const fs::filesystem_error& error) {
        std::cout << "Filesystem error: " << error.what() << std::endl;
        return 1;
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
        return 1;
    }

    return success ? 0 : 1;
}
