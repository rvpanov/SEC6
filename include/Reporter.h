#pragma once
#include <string>
#include<sstream>
#include "Finding.h"

class Reporter {
public:
    static void warning(std::ostringstream& out, const Finding& finding);
    static bool writeText(const std::string& filename, const std::string& text);
};
