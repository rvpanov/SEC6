#pragma once

#include <string>

struct Token {
    std::string value;
    int line = 0;
    int column = 0;
};
