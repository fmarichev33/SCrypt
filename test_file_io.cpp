#include "file_io.hpp"

#include <cassert>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

int main() {
    const std::string test_path = "test_io_tmp.bin";

    // 1. Проверка произвольных байтов, включая 0x00, 0x0A, 0x0D, 0xFF
    std::vector<uint8_t> original = {0x00, 0x41, 0x0D, 0x0A, 0x7F, 0x80, 0xFF};
    assert(write_binary_file(test_path, original));

    std::vector<uint8_t> loaded;
    assert(read_binary_file(test_path, loaded));
    assert(loaded == original);

    // 2. Проверка пустого файла
    const std::vector<uint8_t> empty_data;
    assert(write_binary_file(test_path, empty_data));

    std::vector<uint8_t> loaded_empty = {0x01};
    assert(read_binary_file(test_path, loaded_empty));
    assert(loaded_empty.empty());

    // 3. Проверка несуществующего файла
    std::vector<uint8_t> missing_data;
    assert(!read_binary_file("definitely_missing_12345.bin", missing_data));

    std::remove(test_path.c_str());
    return 0;
}