#pragma once

#include <cstdint>
#include <vector>

class XorCipher {
private:
    uint64_t seed_;
public:
    explicit XorCipher(uint64_t seed);
    void transform(std::vector<uint8_t>& data) const;
};