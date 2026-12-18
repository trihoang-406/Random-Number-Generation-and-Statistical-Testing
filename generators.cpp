#include "generators.h"
#include <random>
#include <cstdint>
using namespace std;

vector<uint64_t> generateLCG(uint64_t x0, int N,uint64_t a, uint64_t c, uint64_t m) {
    vector<uint64_t> result;
    uint64_t currentnum = x0;
    for (int i = 0; i < N; i++) {
        currentnum = (a * currentnum + c)%m;
        result.push_back(currentnum);
    }
    return result;
}

//Hiếu bắt đầu viết hàm generateModernPRNG ở đây
vector<uint64_t> generateModernPRNG(unsigned int seed, int N) {
    vector<uint64_t> result;
    if (N <= 0) return result;
    mt19937_64 generator(seed);
    constexpr double INV_2POW64 = 1.0 / 18446744073709551616.0; // 1 / 2^64
    for (int i = 0; i < N; i++)
    {
        result.push_back(static_cast<double>(generator()) * INV_2POW64);
    }
    return result;
}
