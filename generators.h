#pragma once
#include <vector>

std::vector<long long> generateLCG(long long seed, int N, long long a, long long c, long long m);

std::vector<long long> generateModernPRNG(unsigned int seed, int N);

