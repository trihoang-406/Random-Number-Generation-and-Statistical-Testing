#pragma once
#include <vector>
#include <cstdint>
std::vector<uint64_t> generateLCG(uint64_t x0, int N, uint64_t a, uint64_t c, uint64_t m);

std::vector<uint64_t> generateModernPRNG(unsigned int seed, int N);

