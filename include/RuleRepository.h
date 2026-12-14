#pragma once

#include <string>
#include <vector>
#include "Rule.h"

class RuleRepository {
public:
    static std::vector<Rule> loadFromFile(const std::string& path);
};