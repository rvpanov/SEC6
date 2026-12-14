#include "Reporter.h"
#include <fstream>
#include <iostream>

void Reporter::warning(std::ostream& out, const Finding& f) {
    out << "[WARNING] Line " << f.line << ", Column " << f.column << ": ";
    out << "Unsafe function ";
    out << f.functionName << " (" << f.ruleId << ")\n"
        << "  Context: " << f.context << '\n'
        << "  Severity: " << f.severity << '\n'
        << "  CWE: " << f.cwe << '\n'
        << "  Problem: " << f.message << '\n'
        << "  Recommendation: " << f.safeAlternative << "\n\n";
}

bool Reporter::writeText(const std::string& filename, const std::string& text, bool append) {
    std::ofstream out(filename, append ? std::ios::app : std::ios::trunc);
    if (!out) {
        std::cerr << "Error: cannot create report: " << filename << '\n';
        return false;
    }
    out << text;
    out.close();
    if (!out) {
        std::cerr << "Error: failed to write report: " << filename << '\n';
        return false;
    }
    return true;
}
