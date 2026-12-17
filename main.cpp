#include <iostream>
#include <vector>
#include <cmath>
#include "generators.h"
#include "stat_tests.h"

using namespace std;

double getCriticalValue(int df) {
    double z = 1.6448536; // nhóm chọn alpha = 0.05 nên hằng số z sẽ luôn có giá trị này được tính từ hàm mật độ xác xuất mà ra , lấy diện tích phần bên phải của tích phân)
    double term = 1.0 - (2.0 / (9.0 * df)) + z * std::sqrt(2.0 / (9.0 * df));
    return df * std::pow(term, 3);
}  // hàm get critical value này nhóm đã nhờ Gemini 4 Hydrogen trợ giúp trong cả code và cả tính toán ở hàm này.

int main () {
    // Test của MSSV: 25110068 , Tê: Hoàng Trần Minh Trí đã handtrace trong phần teachback của báo cáo tuần 1
    int numBuckets = 2;
    vector<uint64_t> lcgdata = generateLCG(2,6,3,1,6); 
    double result = chiSquareTest(lcgdata,6,numBuckets);
    double crit = getCriticalValue(numBuckets - 1);
    if (result <= crit) {
        cout << "PASS CHI-SQUARE" << endl;
    } else {
        cout << "FAIL CHI-SQUARE" << endl;
    }
    for (int i = 0; i < lcgdata.size(); i++) {
        cout << lcgdata[i] << " ";
    }
    cout << endl;

    //Test case phần handtrace ở mục 3 ở week1_report.md của nhóm
    int numBuckets2 = 2;
    vector<uint64_t> lcgdata2 = generateLCG(1,6,5,3,8); 
    double result2 = chiSquareTest(lcgdata2,8,numBuckets2);
    double crit2 = getCriticalValue(numBuckets2 - 1);
    if (result2 <= crit2) {
        cout << "PASS CHI-SQUARE" << endl;
    } else {
        cout << "FAIL CHI-SQUARE" << endl;
    }
    for (int i = 0; i < lcgdata2.size(); i++) {
        cout << lcgdata2[i] << " ";
    }
    cout << endl;
    
}