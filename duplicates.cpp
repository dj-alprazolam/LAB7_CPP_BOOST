#include "duplicates.hpp"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <string>

namespace fs = boost::filesystem;

namespace {

// Читает один блок; хвост последнего блока остаётся заполнен нулями
bool readBlock(const fs::path& path, std::uintmax_t offset, std::uintmax_t size,
               std::vector<char>& block) {
    std::fill(block.begin(), block.end(), '\0');
    std::ifstream file;
    file.rdbuf()->pubsetbuf(nullptr, 0);  // без буфера: с диска берётся только нужный блок
    file.open(path.string(), std::ios::binary);
    if (!file) return false;
    file.seekg(static_cast<std::streamoff>(offset));
    const auto count = std::min<std::uintmax_t>(block.size(), size - offset);
    return static_cast<bool>(file.read(block.data(), static_cast<std::streamsize>(count)));
}

}  // namespace

std::vector<std::vector<fs::path>> findDuplicates(const std::vector<fs::path>& files,
                                                  std::uintmax_t size, std::size_t blockSize,
                                                  HashFunction hash) {
    struct Group {
        std::vector<fs::path> files;
        std::uintmax_t offset;
    };

    std::vector<std::vector<fs::path>> result;
    std::vector<Group> queue{{files, 0}};
    std::vector<char> block(blockSize);

    while (!queue.empty()) {
        const Group group = std::move(queue.back());
        queue.pop_back();
        if (group.files.size() < 2) continue;
        if (group.offset >= size) {
            result.push_back(group.files);
            continue;
        }

        std::map<std::string, std::vector<fs::path>> parts;
        for (const auto& path : group.files) {
            if (readBlock(path, group.offset, size, block))
                parts[hash(block)].push_back(path);
            else
                std::cerr << "bayan: не удалось прочитать " << path.string() << '\n';
        }
        for (auto& part : parts)
            queue.push_back({std::move(part.second), group.offset + blockSize});
    }
    return result;
}
