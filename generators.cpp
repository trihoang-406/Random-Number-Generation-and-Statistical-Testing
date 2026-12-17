#include "generators.h"
#include <random>
using namespace std;
vector<long long> generateLCG(long long seed, int N, long long a, long long c, long long m) {
    vector<long long> result;
    long long currentnum = seed;
    for (int i = 0; i < N; i++) {
        currentnum = (a * currentnum + c)%m;
        result.push_back(currentnum);
    }
    return result;
}
