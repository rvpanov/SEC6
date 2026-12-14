#include <cstdio>

void size_examples(const char* input, char* external) {
    char output[10] = {};
    char line[20] = {};
    std::snprintf(output, 100, "%s", input);
    std::fgets(line, 50, stdin);
    std::snprintf(external, 32, "%s", input);
    std::snprintf(output, sizeof(output), "%s", input);
}
