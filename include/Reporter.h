#pragma once
#include <ostream>
#include <string>
#include "Finding.h"

class Reporter {
public:
    static void warning(std::ostream& out, const Finding& finding);
    static bool writeText(const std::string& filename, const std::string& text,
                          bool append = false);
};
