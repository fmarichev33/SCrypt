#pragma once

#include <cstdint>
#include <string>
#include <vector>

bool read_binary_file(const std::string& path, std::vector<uint8_t>& out_data);
bool write_binary_file(const std::string& path, const std::vector<uint8_t>& data);