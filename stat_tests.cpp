#include "stat_tests.h"
#include <cstdint>
double chiSquareTest(const std::vector<uint64_t>& data, uint64_t m, int numBuckets) {
    if(data.size() < 1 || m < 1 || numBuckets < 1) {
        return -1.0;
    }
    std::vector<double> buckets (numBuckets,0);
    
    for (int i = 0; i < data.size(); i++) {
        uint64_t x = data[i];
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
    if (data.size() < 2 || m == 0 || numBuckets < 1) return -1.0;

    std::vector<long long> buckets(numBuckets * numBuckets, 0);

    for (size_t i = 0; i + 1 < data.size(); i++) {
        int b1 = (data[i] * 1.0 / m) * numBuckets;
        int b2 = (data[i + 1] * 1.0 / m) * numBuckets;
        if (b1 < 0) b1 = 0;
        if (b1 >= numBuckets) b1 = numBuckets - 1;
        if (b2 < 0) b2 = 0;
        if (b2 >= numBuckets) b2 = numBuckets - 1;
        buckets[b1 * numBuckets + b2]++;
    }

    double chiSquare = 0.0;
    int totalBuckets = numBuckets * numBuckets;
    double expected = (data.size() - 1.0)/ totalBuckets;
    for (int i = 0; i < totalBuckets; i++) {
        double difference = buckets[i] - expected;
        chiSquare += (difference * difference) / expected;      
    }
    return chiSquare;
}
