#include "file_io.hpp"

#include <cstdint>
#include <fstream>
#include <ios>
#include <string>
#include <vector>

bool read_binary_file(const std::string& path, std::vector<uint8_t>& out_data) {
    std::ifstream in(path, std::ios::binary | std::ios::ate);
    if (!in.is_open()) {
        return false;
    }
    const auto file_size = in.tellg();
    if (file_size < 0) {
        return false;
    }
    out_data.clear();
    if (file_size == 0) {
        return true;
    }
    out_data.resize(static_cast<std::size_t>(file_size));
    if (!in.seekg(0, std::ios::beg)) {
        return false;
    }

    in.read(reinterpret_cast<char*>(out_data.data()), file_size);
    return static_cast<bool>(in);
}

bool write_binary_file(const std::string& path, const std::vector<uint8_t>& data) {
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    if (!out.is_open()) {
        return false;
    }
    if (!data.empty()) {
        out.write(reinterpret_cast<const char*>(data.data()),
                  static_cast<std::streamsize>(data.size()));
    }

    return static_cast<bool>(out);
}