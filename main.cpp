#include "cipher.hpp"
#include "file_io.hpp"

#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

int main() {
    const std::string input_path = "input.bin";
    const std::string output_path = "output.bin";
    const uint64_t seed = 123456789ULL;

    std::vector <uint8_t> data;
    if (!read_binary_file(input_path, data)) {
        std::cerr << "Failed to read file: " << input_path << '\n';
        return 1;
    }

    XorCipher cipher(seed);
    cipher.transform(data);

    if (!write_binary_file(output_path, data)) {
        std::cerr << "Failed to write file: " << output_path << '\n';
        return 1;
    }
    std::cout << "Done. Processed bytes: " << data.size() << '\n';
    return 0;
}