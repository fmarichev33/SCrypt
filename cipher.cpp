#include "cipher.hpp"

#include <cstdint>
#include <vector>
#include <random>

XorCipher::XorCipher(uint64_t seed)
    : seed_(seed) {}

void XorCipher::transform(std::vector<uint8_t>& data) const {
    std::mt19937_64 rng(seed_);
    std::uniform_int_distribution<unsigned int> dist(0, 255);

    for (std::size_t i = 0; i < data.size(); ++i) {
        const auto byte_mask = static_cast<uint8_t>(dist(rng));
        data[i] ^= byte_mask;
    }
}   