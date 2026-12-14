#include <cstdio>
#include <cstdarg>

void legacy_format(const char* format, ...) {
    char output[32];
    va_list args;
    va_start(args, format);
    std::vsprintf(output, format, args);
    va_end(args);
}
