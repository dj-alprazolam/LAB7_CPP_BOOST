#include "duplicates.hpp"
#include "hash.hpp"
#include "scanner.hpp"

#include <boost/algorithm/string.hpp>
#include <boost/program_options.hpp>

#include <iostream>
#include <string>
#include <vector>

namespace fs = boost::filesystem;
namespace po = boost::program_options;

int main(int argc, char* argv[]) {
    try {
        using Strings = std::vector<std::string>;

        po::options_description options("Параметры");
        options.add_options()
            ("help,h", "справка")
            ("dir,d", po::value<Strings>()->multitoken()->composing(), "директории для сканирования")
            ("exclude,e", po::value<Strings>()->multitoken()->composing(), "директории-исключения")
            ("level,l", po::value<int>()->default_value(0), "уровень вложенности")
            ("min-size,m", po::value<long long>()->default_value(2), "минимальный размер файла, байт")
            ("mask,k", po::value<Strings>()->multitoken()->composing(), "маски имён файлов")
            ("block-size,s", po::value<long long>()->default_value(4096), "размер блока S, байт")
            ("hash,a", po::value<std::string>()->default_value("crc32"), "crc32 или md5");

        po::variables_map vm;
        po::store(po::parse_command_line(argc, argv, options), vm);
        po::notify(vm);

        if (vm.count("help")) {
            std::cout << options << '\n';
            return 0;
        }

        const auto list = [&](const char* name) {
            return vm.count(name) ? vm[name].as<Strings>() : Strings{};
        };

        const int level = vm["level"].as<int>();
        const long long minSize = vm["min-size"].as<long long>();
        const long long blockSize = vm["block-size"].as<long long>();
        const std::string hashName = boost::to_lower_copy(vm["hash"].as<std::string>());

        if (level < 0 || minSize < 0 || blockSize <= 0) {
            std::cerr << "bayan: level и min-size не меньше 0, block-size больше 0\n";
            return 1;
        }
        if (hashName != "crc32" && hashName != "md5") {
            std::cerr << "bayan: неизвестный алгоритм: " << hashName << '\n';
            return 1;
        }
        const HashFunction hash = hashName == "md5" ? hashMd5 : hashCrc32;

        Scanner scanner(list("exclude"), level, static_cast<std::uintmax_t>(minSize), list("mask"));
        Strings dirs = list("dir");
        if (dirs.empty()) dirs.push_back(".");
        for (const auto& dir : dirs) scanner.scan(dir);

        bool first = true;
        for (const auto& entry : scanner.files()) {
            const std::vector<fs::path> files(entry.second.begin(), entry.second.end());
            for (const auto& group : findDuplicates(files, entry.first,
                                                    static_cast<std::size_t>(blockSize), hash)) {
                if (!first) std::cout << '\n';
                first = false;
                for (const auto& path : group) std::cout << path.string() << '\n';
            }
        }
    } catch (const std::exception& error) {
        std::cerr << "bayan: " << error.what() << '\n';
        return 1;
    }
}
