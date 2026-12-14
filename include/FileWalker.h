#pragma once
#include <filesystem>
#include <vector>

class FileWalker {
public:
    static bool isSource(const std::filesystem::path& path);
    static bool sameFile(const std::filesystem::path& a,
                         const std::filesystem::path& b);
    static std::vector<std::filesystem::path> collect(
        const std::filesystem::path& directory);
};
