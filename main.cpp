#include <iostream>
#include <vector>
#include <cmath>
#include "generators.h"
#include "stat_tests.h"
#include <cstdint>
#include <cassert>
#include <limits>
#include <chrono>
using namespace std;

double getCriticalValue(int df) {
    double z = 1.6448536; // nhóm chọn alpha = 0.05 nên hằng số z sẽ luôn có giá trị này được tính từ hàm mật độ xác xuất mà ra , lấy diện tích phần bên phải của tích phân)
    double term = 1.0 - (2.0 / (9.0 * df)) + z * std::sqrt(2.0 / (9.0 * df));
    return df * std::pow(term, 3);
}  // hàm get critical value này nhóm đã nhờ Gemini 4 Hydrogen trợ giúp trong cả code và cả tính toán ở hàm này.

// Helper: chi2 hợp lệ để so sánh (loại sentinel -1.0 và NaN)
static inline bool isValidChi2(double x) {
    return x >= 0.0 && std::isfinite(x);
}
int main () {
    // Test của MSSV: 25110068 , Tên: Hoàng Trần Minh Trí đã handtrace trong phần teachback của báo cáo tuần 1
   int numBuckets = 2;
    vector<uint64_t> lcgdata = generateLCG(2,6,3,1,6);
    vector<uint64_t> lcgdata1 = generateModernPRNG(2,6);
    double result = chiSquareTest(lcgdata,6,numBuckets);
    double result1 = chiSquareTest(lcgdata1,UINT64_MAX,numBuckets);
    double resultSerialPairs = serialPairsTest(lcgdata,6,numBuckets);
    double resultSerialPairs1 = serialPairsTest(lcgdata1,UINT64_MAX,numBuckets);
    double crit = getCriticalValue(numBuckets - 1);
    double critSerial = getCriticalValue(numBuckets * numBuckets - 1);
    for (int i = 0; i < lcgdata.size(); i++) {
        cout << lcgdata[i] << " ";
    }
    cout << endl;
    if (result <= crit && result > -1 && resultSerialPairs <= critSerial && resultSerialPairs > -1) {
        cout << "PASSED" << endl;
    } else {
        cout << "FAILED" << endl;
    }
    for (int i = 0; i < lcgdata1.size(); i++) {
        cout << lcgdata1[i] << " ";
    }
    cout << endl;    
    if (result1 <= crit && result1 > -1 && resultSerialPairs1 <= critSerial && resultSerialPairs1 > -1) {
        cout << "PASSED" << endl;
    } else {
        cout << "FAILED" << endl;
    }

    //Test case phần handtrace ở mục 3 ở week1_report.md của nhóm
    int numBuckets2 = 2;
    vector<uint64_t> lcgdata2 = generateLCG(1,6,5,3,8); 
    double result2 = chiSquareTest(lcgdata2,8,numBuckets2);
    double crit2 = getCriticalValue(numBuckets2 - 1);
    double resultSerialPairs2 = serialPairsTest(lcgdata2,8,numBuckets2);
    double critSerial2 = getCriticalValue(numBuckets2*numBuckets2 - 1);
    for (int i = 0; i < lcgdata2.size(); i++) {
        cout << lcgdata2[i] << " ";
    }
    cout << endl;
    if (result2 <= crit2 && result2 > -1 && resultSerialPairs2 <= critSerial2 && resultSerialPairs2 > -1) {
        cout << "PASSED" << endl;
    } else {
        cout << "FAILED" << endl;
    }
    // Test của MSSV: 25110021 , Tên: Trần Trương Trung Hiếu đã handtrace trong phần teachback của báo cáo tuần 1

    {
        cout << "\n[TEST 1 - Hand-trace Week-1 serialPairsTest]\n";

        const uint64_t A = 5, C = 3, M = 8, X0 = 1;
        const int N = 6;
        const int K = 2;

        vector<uint64_t> lcg_data = generateLCG(X0, N, A, C, M);

        cout << "  raw data: ";
        for (auto v : lcg_data) cout << v << " ";
        cout << "\n";

        // Verify raw data khớp hand-trace trước khi assert chi2
        const vector<uint64_t> expected_raw = {0, 3, 2, 5, 4, 7};
        assert(lcg_data.size() == expected_raw.size());
        for (size_t i = 0; i < expected_raw.size(); ++i) {
            assert(lcg_data[i] == expected_raw[i]);
        }
        cout << "  Raw LCG khop hand-trace: [0, 3, 2, 5, 4, 7]\n";

        double chi2 = serialPairsTest(lcg_data, M, K);

        // BẪY 1: check invalid TRƯỚC khi so crit
        if (!isValidChi2(chi2)) {
            cout << "  serialPairsTest tra -1.0 (input khong hop lệ) — SKIP\n";
            return 1;
        }

        double crit = getCriticalValue(K * K - 1);  // df = 3

        cout << "  chi2 = " << chi2 << " (ky vong = 2.2)\n";
        cout << "  crit(df=3, alpha = 0.05) ~ " << crit << "\n";
        cout << "  -> " << (chi2 <= crit ? "PASS" : "FAIL") << "\n";

        // Assert CHÍNH XÁC vì là hand-trace
        assert(std::fabs(chi2 - 2.2) < 1e-9);
        assert(chi2 <= crit);
    }
    // TEST 2 — generateModernPRNG: determinism + range + mean
    {
        cout << "\n[TEST 2  Modern PRNG properties]\n";

        const int N = 10000;
        const uint64_t SEED = 12345;

        auto mt1 = generateModernPRNG(SEED, N);
        auto mt2 = generateModernPRNG(SEED, N);

        // 2a. Size + determinism
        assert(mt1.size() == static_cast<size_t>(N));
        for (int i = 0; i < N; ++i) assert(mt1[i] == mt2[i]);
        cout << "   2a. Determinism: cung seed -> cung chuoi\n";

        // 2b. Mean chuẩn hóa ≈ 0.5
        //     sum ≈ N · (2^64−1)/2 → mean_norm = sum/N/2^64 ≈ 0.5
        long double sum = 0;
        for (auto v : mt1) sum += static_cast<long double>(v);

        // 2^64 chính xác qua ldexp (tránh literal tròn trên MSVC)
        const long double TWO_POW_64 = std::ldexp(1.0L, 64);
        long double mean_norm = sum / static_cast<long double>(N) / TWO_POW_64;

        cout << "   2b. mean_norm = " << static_cast<double>(mean_norm)
             << " (ky vong ~ 0.5)\n";
        // ±3σ cho N=10^4: ±0.0087 → nới [0.48, 0.52]
        assert(mean_norm > 0.48L && mean_norm < 0.52L);
    }

    // ================================================================
    // TEST 3 — serialPairsTest trên Modern PRNG, N lớn
    // ================================================================
    {
        cout << "\n[TEST 3 - serialPairsTest N=10000, k=10 tren mt19937_64]\n";

        const int N = 10000;
        const int K = 10;
        auto mt = generateModernPRNG(12345, N);

        // BẪY: dùng UINT64_MAX (2^64−1), KHÔNG phải 1ULL<<64 (UB)
        double chi2 = serialPairsTest(mt, UINT64_MAX, K);

        if (!isValidChi2(chi2)) {
            cout << "   SKIP - input khong hop le\n";
            return 1;
        }

        double crit = getCriticalValue(K * K - 1);  // df = 99

        cout << "  chi2 = " << chi2 << "\n";
        cout << "  crit(df=99, alpha =0.05) ~ " << crit << "\n";
        cout << "  -> " << (chi2 <= crit ? "PASS" : "FAIL") << "\n";

        assert(chi2 <= crit);
    }

    // ================================================================
    // TEST 4 — Edge cases (Rubric Tuần 2 bắt buộc)
    // ================================================================
    {
        cout << "\n[TEST 4 - Edge cases]\n";

        // 4a. N ≤ 0 → vector rỗng
        assert(generateModernPRNG(12345,   0).empty());
        assert(generateModernPRNG(12345,  -5).empty());
        assert(generateModernPRNG(12345, -100).empty());
        cout << "[PASS] 4a. N <= 0 -> vector rong\n";

        // 4b. seed = 0: mt19937_64 KHÔNG degenerate
        auto z = generateModernPRNG(0, 100);
        assert(z.size() == 100);
        bool any_nonzero = false;
        for (auto v : z) if (v != 0) { any_nonzero = true; break; }
        assert(any_nonzero);
        cout << "[PASS] 4b. seed = 0 khong degenerate\n";

        // 4c. serialPairsTest — input không hợp lệ → -1.0
        vector<uint64_t> v_empty;
        vector<uint64_t> v_one   = {123};
        vector<uint64_t> v_two   = {123, 456};

        assert(serialPairsTest(v_empty, UINT64_MAX, 10) == -1.0);
        assert(serialPairsTest(v_one,   UINT64_MAX, 10) == -1.0);
        assert(serialPairsTest(v_two,   UINT64_MAX,  0) == -1.0);
        cout << "[PASS] 4c. Input khong hop le -> -1.0\n";
    }

    // ================================================================
    // TEST 5 — Đối chứng LCG Knuth vs Modern PRNG
    // ================================================================
    {
        cout << "\n [TEST 5 - LCG Knuth vs Modern PRNG (N=10000, k=10)]\n";

        const int N = 10000;
        const int K = 10;
        const uint64_t M32 = 1ULL << 32;

        auto lcg_knuth = generateLCG(12345, N, 1664525, 1013904223, M32);
        auto mt_ref    = generateModernPRNG(12345, N);

        double chi2_lcg = serialPairsTest(lcg_knuth, M32,        K);
        double chi2_mt  = serialPairsTest(mt_ref,    UINT64_MAX, K);
        double crit     = getCriticalValue(K * K - 1);

        if (!isValidChi2(chi2_lcg) || !isValidChi2(chi2_mt)) {
            cout << "  SKIP — input khong hop le\n";
            return 1;
        }

        cout << "  LCG Knuth   : chi2 = " << chi2_lcg
             << " -> " << (chi2_lcg <= crit ? "PASS" : "FAIL") << "\n";
        cout << "  Modern PRNG : chi2 = " << chi2_mt
             << " -> " << (chi2_mt <= crit ? "PASS" : "FAIL") << "\n";
        cout << "  crit(df=99, alpha = 0.05) ~ " << crit << "\n";

        assert(chi2_lcg <= crit);
        assert(chi2_mt  <= crit);
    }
    // Bộ tham số RANDU 
    int bucketsRANDU = 16;
    vector<uint64_t> lcgdataRANDU = generateLCG(1,10000,4,2,16);
    double resultRANDU = chiSquareTest(lcgdataRANDU,16,bucketsRANDU);
    double resultSerialPairsRANDU = serialPairsTest(lcgdataRANDU,16,4);  
    double critRANDU = getCriticalValue(bucketsRANDU - 1);
    double critSerialRANDU = getCriticalValue(4*4 - 1);
    if (resultRANDU <= critRANDU && resultRANDU > -1 && resultSerialPairsRANDU <= critSerialRANDU && resultSerialPairsRANDU > -1) {
        cout << "RANDU TEST PASSED" << endl;
    } else {
        cout << "RANDU TEST FAILED" << endl;
    }
    // BENCHMARK — Đo thời gian thực thi cho phân tích độ phức tạp O(N)(Phần này nhóm dùng code do Gemini 4 Helium generate ra để có thể theo dõi thời gian chạy của các hàm)
    {
    cout << "\n[BENCHMARK - O(N) Analysis]\n";
    const uint64_t M32 = 1ULL << 32;
    vector<int> Ns = {1000, 10000, 100000, 1000000};
    cout << "N,LCG_ms,MT64_ms,Chi2_ms,Serial_ms\n";
    for (int n : Ns) {
        auto t0 = chrono::high_resolution_clock::now();
        auto data_lcg = generateLCG(12345, n, 1664525, 1013904223, M32);
        auto t1 = chrono::high_resolution_clock::now();
        auto data_mt = generateModernPRNG(12345, n);
        auto t2 = chrono::high_resolution_clock::now();
        chiSquareTest(data_lcg, M32, 16);
        auto t3 = chrono::high_resolution_clock::now();
        serialPairsTest(data_lcg, M32, 4);
        auto t4 = chrono::high_resolution_clock::now();

        double ms_lcg    = chrono::duration<double, milli>(t1 - t0).count();
        double ms_mt     = chrono::duration<double, milli>(t2 - t1).count();
        double ms_chi2   = chrono::duration<double, milli>(t3 - t2).count();
        double ms_serial = chrono::duration<double, milli>(t4 - t3).count();

        cout << n << ","
            << ms_lcg << ","
            << ms_mt << ","
            << ms_chi2 << ","
            << ms_serial << "\n";
        }
    }
    // Hàm in dữ liệu tần suất 16 buckets để vẽ histogram, theo dõi số lượng phần tử rơi vào từng bucket
    {
        const int N_HIST = 10000;
        const int K_HIST = 16;
        const uint64_t M32 = 1ULL << 32;

        auto printBuckets = [&](const char* name, const vector<uint64_t>& data, uint64_t m) {
            vector<int> counts(K_HIST, 0);
            for (uint64_t x : data) {
                int b = static_cast<int>((static_cast<long double>(x) / static_cast<long double>(m)) * K_HIST);
                if (b >= K_HIST) b = K_HIST - 1;
                counts[b]++;
            }
            cout << name << ": ";
            for (int c : counts) cout << c << " ";
            cout << "\n";
        };

        cout << "\n[HISTOGRAM DATA - N=10000, k=16]\n";
        printBuckets("LCG_Knuth", generateLCG(12345, N_HIST, 1664525, 1013904223, M32), M32);
        printBuckets("MT64",      generateModernPRNG(12345, N_HIST), UINT64_MAX);
        printBuckets("RANDU",     generateLCG(1, N_HIST, 4, 2, 16), 16);
    }

    return 0;
}
