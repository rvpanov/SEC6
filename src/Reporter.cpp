#include "Reporter.h"
#include <fstream>
#include <iostream>

void Reporter::warning(std::ostringstream& out, const Finding& f) {
    out << "[WARNING] Line " << f.line << ", Column " << f.column << ": ";
    out << "Unsafe function ";
    out << f.vulnerable << " (" << f.id << ")\n"
        << "  Context: " << f.context << '\n'
        << "  Severity: " << f.severity << '\n'
        << "  CWE: " << f.cwe << '\n'
        << "  Problem: " << f.problem << '\n'
        << "  Recommendation: " << f.recommendation << "\n\n";
}

bool Reporter::writeText(const std::string& filename, const std::string& text) {
    std::ofstream out(filename);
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
