#include "CommandLineParser.h"
#include <stdexcept>

CommandLineOptions CommandLineParser::parse(const std::vector<std::string>& args) {
    if (args.empty()) {
        throw std::invalid_argument("Missing source path");
    }
    if (args.size() > 3) {
        throw std::invalid_argument("Too many positional arguments");
    }
    for (const auto& arg : args) {
        if (arg.empty() || arg[0] == '-') {
            throw std::invalid_argument("Invalid positional argument: " + arg);
        }
    }

    CommandLineOptions options;
    options.path = args[0];
    if (args.size() >= 2) options.reportFilename = args[1];
    if (args.size() == 3) options.rulesFile = args[2];
    return options;
}
