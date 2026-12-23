#include <fstream>
#include <iostream>
#include <filesystem>
#include <iterator>
#include <stdexcept>
#include <string>

#include "sluice_core/operations.hpp"
#include "sluice_core/parser.hpp"

namespace {
    std::string read_file(const std::filesystem::path& path) {
        std::ifstream file(path, std::ios::binary);
        if (!file) {
            throw std::runtime_error("Could not open file: " + path.string());
        }

        return std::string(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
    }
}

int main() {
    const auto text = read_file("test_files/simple_statement.csv");
    const auto doc = sluice::parse(text);

    const auto res = sluice::project(sluice::take(doc, 10), {"merchant", "amount"});

    return 0;
}
