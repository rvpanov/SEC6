#include <cstdio>
#include <string>

void safer_examples(const char* input) {
    char output[32] = {};
    char line[64] = {};
    std::snprintf(output, 32, "%s", input);
    std::fgets(line, 64, stdin);
    std::string text = input;
}
