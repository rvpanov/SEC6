#include <cstdio>
#include <cstring>

void unsafe_examples(const char* input) {
    char buffer[16] = {};
    std::strcpy(buffer, input);
    std::sprintf(buffer, "%s", input);
    std::strcat(buffer, input);
    std::scanf("%s", buffer);
    std::memcpy(buffer, input, 16);
}
