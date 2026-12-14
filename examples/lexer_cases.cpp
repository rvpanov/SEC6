#include <cstring>

void lexer_examples(const char* input) {
    char buffer[32] = {};
    // strcpy(buffer, input);
    /* sprintf(buffer, "%s", input);
       gets(buffer); */
    const char* text = "strcpy(buffer, input)";
    const char* raw = R"demo(
        gets(buffer);
        sprintf(buffer, "%s", input);
    )demo";
    std::strcpy /* comment */
        (buffer, input);
    (void)text;
    (void)raw;
}
