#pragma once
#include <filesystem>
#include <vector>

class FileWalker {
public:
    static bool sameFile(const std::filesystem::path& a,
                         const std::filesystem::path& b);
    static std::vector<std::filesystem::path> collect(
        const std::filesystem::path& directory);
    static bool isSource(const std::filesystem::path& path);
};
