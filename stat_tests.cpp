#include "stat_tests.h"
#include <cstdint>
double chiSquareTest(const std::vector<uint64_t>& data, uint64_t m, int numBuckets) {
    if(data.size() < 1 || m < 1 || numBuckets < 1) {
        return -1.0;
    }
    std::vector<double> buckets (numBuckets,0);
    
    for (int i = 0; i < data.size(); i++) {
        long long x = data[i];
        double u = (x * 1.0) / m;
        
        int bucket = u * numBuckets;
        if (bucket >= numBuckets) {
            bucket = numBuckets - 1;
        }
        buckets[bucket]++;
    }
    double chiSquare = 0.0;
    double expected = (data.size() * 1.0)/numBuckets;
    for (int i = 0; i < numBuckets; i++) {
        double difference = buckets[i] - expected;
        chiSquare += (difference * difference) / expected;      
    }
    return chiSquare;
}
double serialPairsTest(const std::vector<uint64_t>& data, uint64_t m, int numBuckets) {
    if(data.size() < 2 || m == 0 || numBuckets < 1) {
        return -1.0;
    }
    const size_t n = data.size();
    const size_t kk = static_cast<size_t>(numBuckets) * numBuckets;
    std::vector<long long> buckets(kk, 0);
    auto clamp = [&](int b)
    {
        if (b < 0) return 0;
        if (b >= numBuckets) return numBuckets - 1;
        return b;
    };

    const double dm = static_cast<double>(m);
    for (size_t i = 0; i+1 < n; ++i)
    {
        double u1 = static_cast<double>(data[i]) / dm;
        double u2 = static_cast<double>(data[i+1]) / dm;
        int b1 = clamp(static_cast<int>(u1 * numBuckets));
        int b2 = clamp(static_cast<int>(u2 * numBuckets));
        buckets[static_cast<size_t>(b1) * numBuckets + b2]++;
    }
    const double expected = static_cast<double>(n - 1) / static_cast<double>(kk);
    if (expected <= 0.0) return -1.0;
    double chiSquare = 0.0;
    for (long long count : buckets)
    {
        double d = static_cast<double>(count) - expected;
        chiSquare += (d * d) / expected;
    }
    return chiSquare;
}
