#include "FileWalker.h"
#include <algorithm>
#include <stdexcept>

namespace fs = std::filesystem;

bool FileWalker::isSource(const fs::path& path) {
    auto ext = path.extension().string();
    return ext == ".cpp" || ext == ".c" || ext == ".hpp" || ext == ".h";
}

bool FileWalker::sameFile(const fs::path& a, const fs::path& b) {
    return fs::weakly_canonical(a) == fs::weakly_canonical(b) ||
           (fs::exists(a) && fs::exists(b) && fs::equivalent(a, b));
}

std::vector<fs::path> FileWalker::collect(const fs::path& directory) {
    if (!fs::is_directory(directory))
        throw std::runtime_error("directory not found");
    std::vector<fs::path> files;
    for (const auto& entry : fs::recursive_directory_iterator(directory)) {
        if (entry.is_regular_file() && isSource(entry.path()))
            files.push_back(entry.path());
    }
    std::sort(files.begin(), files.end());
    return files;
}
