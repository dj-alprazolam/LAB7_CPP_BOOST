#pragma once

#include "hash.hpp"

#include <boost/filesystem.hpp>

#include <cstdint>
#include <vector>

// Делит файлы одного размера на группы, читая блоки по одному.
// Файл, оставшийся в группе один, дальше не читается
std::vector<std::vector<boost::filesystem::path>> findDuplicates(
    const std::vector<boost::filesystem::path>& files, std::uintmax_t size,
    std::size_t blockSize, HashFunction hash);
