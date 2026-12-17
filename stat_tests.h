#pragma once
#include <vector>
#include <cstdint>
double chiSquareTest(const std::vector<uint64_t>& data, uint64_t m, int numBuckets);
double serialPairsTest(const std::vector<uint64_t>& data, uint64_t m, int numBuckets);