# Báo Cáo Tiến Độ Tuần 2 (Week 2 Report)
**Đề tài (Project Topic):** Random Number Generation and Statistical Testing  
**Môn học:** Cấu trúc dữ liệu và Giải thuật (DASA240179E_01FIE)  
**GVHD:** Huỳnh Xuân Phụng  
**Thành viên nhóm:**
- Thành viên 1: Hoàng Trần Minh Trí – MSSV: 25110068
- Thành viên 2: Trần Trương Trung Hiếu – MSSV: 25110021  
## Phần 0: Thông Tin Repository, Commit & Công Việc Tuần 2

### 1. Liên kết GitHub & Lịch sử Commit Tuần 2
- **Link Repository:** https://github.com/trihoang-406/Random-Number-Generation-and-Statistical-Testing
- **Thư mục bằng chứng (Evidence):** `evidence/`
- **Danh sách Commit trong Tuần 2:**
  - `dfffee8`: Thêm khung dự án, khai báo các hàm trong các file headers(chiSquareTest, serialPairsTest trong stat_tests.h và generateLCG, generateModernPRNG trong generators.h) và viết thêm hàm generateLCG trong generators.cpp
  - `e1f9c37`: Đồng bộ uint64_t cho các hàm thay vì long long, viết thêm chiSquareTest stat_tests.cpp, chạy test case trong phần handtrace của báo cáo phần 1 và khai báo thêm serialPairsTest trong stat_tests.h
  - `5dd41e6`: Đã cập nhật hàm generateModernPRNG và serialPairsTest
  - `8f7ac7a`: Cập nhật test của TV có MSSV là 25110021 lên main
  - `5313f7a`: Chỉnh sửa và cập nhật code hàm generateModernPRNG và serialPairsTest, chỉnh sửa test trong main.cpp củaa Hoàng Trần Minh Trí và thêm điều kiện serialPairsTest vào từng test case, thêm test case có sử dụng ModernPRNG va chỉnh sửa lỗi kí tự trong code test ở main.cpp của Trần Trương Trung Hiếu

### 2. Công việc đã làm & Số giờ thực hiện của từng thành viên (Tuần 2)
- **Thành viên 1 – Hoàng Trần Minh Trí (MSSV: 25110068) – Tổng thời gian: 9 giờ**
  - Thêm khung dự án, khai báo các hàm trong các file headers(chiSquareTest, serialPairsTest trong stat_tests.h và generateLCG, generateModernPRNG trong generators.h) và viết thêm hàm generateLCG trong generators.cpp
  - Đồng bộ uint64_t cho các hàm thay vì long long, viết thêm chiSquareTest stat_tests.cpp, chạy test case trong phần handtrace của báo cáo phần 1 và khai báo thêm serialPairsTest trong stat_tests.h
  - Phân tích và viết báo cáo tuần 2.
  - Review, đồng bộ code, fix lỗi code và commit
- **Thành viên 2 – Trần Trương Trung Hiếu (MSSV: 25110021) – Tổng thời gian: 8 giờ**
  - Cập nhật hàm generateModernPRNG và serialPairsTest
  - Áp dụng và thử các test case đã được nêu ở phần test plan trong báo cáo tuần 1
  - Tham giá phân tích đánh giá và kiểm thử các hàm và thống nhất cách triển khai thuật toán

## Phần 1: Giải thích cốt lõi project theo từng dòng(Line-level explanation of the core routine)
### 1. Các hàm sinh số 
## Triển khai bộ sinh số giả ngẫu nhiên LCG (`generateLCG`)

### Mã nguồn
```cpp
vector<uint64_t> generateLCG(uint64_t x0, int N, uint64_t a, uint64_t c, uint64_t m) {
    vector<uint64_t> result;
    uint64_t currentnum = x0;
    for (int i = 0; i < N; i++) {
        currentnum = (a * currentnum + c) % m;
        result.push_back(currentnum);
    }
    return result;
}
```

### Giải thích chi tiết từng dòng 

* **`vector<uint64_t> generateLCG(uint64_t x0, int N, uint64_t a, uint64_t c, uint64_t m)`**
  Khai báo hàm trả về một mảng động các số nguyên không dấu 64-bit (`uint64_t`), nhận vào 5 tham số chuẩn của công thức LCG (`X(n+1) = (a * X(n) + c) mod m`)::
  * `x0`: Hạt giống khởi đầu (*seed*).
  * `N`: Số lượng số ngẫu nhiên cần sinh.
  * `a`: Hệ số nhân (*multiplier*).
  * `c`: Hệ số cộng (*increment*).
  * `m`: Số chia (*modulus*), giới hạn phạm vi kết quả trong đoạn `[0, m - 1]`.
  Việc dùng `uint64_t` giúp đảm bảo các giá trị không bị âm và mở rộng không gian lưu trữ, hạn chế tràn số.

* **`vector<uint64_t> result;`**
  Khởi tạo một vector rỗng để lưu trữ toàn bộ chuỗi $N$ số giả ngẫu nhiên sau khi sinh ra.

* **`uint64_t currentnum = x0;`**
  Tạo biến lưu trạng thái hiện tại của dãy số và gán giá trị ban đầu bằng hạt giống `x0`. Biến này sẽ được cập nhật liên tục sau mỗi bước lặp để làm đầu vào cho bước tiếp theo.

* **`for (int i = 0; i < N; i++)`**
  Vòng lặp chạy đúng `N` lần để tạo ra đủ `N` phần tử cho chuỗi dữ liệu đầu ra.

* **`currentnum = (a * currentnum + c) % m;`**
  Áp dụng trực tiếp công thức hồi quy tuyến tính của LCG để tính số tiếp theo dựa trên số trước đó (`currentnum`), sau đó chia lấy dư cho `m` để giữ giá trị nằm trong khoảng `[0, m - 1]`.

* **`result.push_back(currentnum);`**
  Thêm số vừa tính được vào cuối mảng `result`.

* **`return result;`**
  Trả về vector chứa đầy đủ $N$ số giả ngẫu nhiên để chuyển sang các hàm kiểm định thống kê (`chiSquareTest` và `serialPairsTest`).

### Độ phức tạp thuật toán
* **Thời gian:** `O(N)` — do vòng lặp thực hiện đúng $N$ lần và các phép toán bên trong đều có độ phức tạp `O(1)`.
* **Không gian:** `O(N)` — do cần lưu trữ mảng `result` chứa N phần tử.

## Triển khai bộ sinh số giả ngẫu nhiên hiện đại (`generateModernPRNG`)

### Mã nguồn
```cpp
vector<uint64_t> generateModernPRNG(uint64_t seed, int N) {
    vector<uint64_t> result;
    if (N <= 0) return result;
    std::mt19937_64 generator(seed);
    for (int i = 0; i < N; i++) {
        result.push_back(generator());
    }
    return result;
}
```

### Giải thích chi tiết từng dòng

* **`vector<uint64_t> generateModernPRNG(uint64_t seed, int N)`**
  Khai báo hàm trả về mảng động các số nguyên không dấu 64-bit (`uint64_t`), nhận vào 2 tham số:
  * `seed`: Hạt giống khởi đầu để đảm bảo tính tái lập (cùng một `seed` sẽ luôn sinh ra đúng một dãy số giống nhau).
  * `N`: Số lượng số giả ngẫu nhiên cần sinh.

* **`vector<uint64_t> result;`**
  Khởi tạo vector rỗng để lưu trữ dãy `N` số ngẫu nhiên đầu ra.

* **`if (N <= 0) return result;`**
  Kiểm tra điều kiện biên: nếu số lượng yêu cầu không hợp lệ (âm hoặc bằng 0), hàm trả về ngay vector rỗng để tránh chạy vòng lặp thừa hoặc gây lỗi.

* **`std::mt19937_64 generator(seed);`**
  Khởi tạo bộ sinh số giả ngẫu nhiên **Mersenne Twister 64-bit** (`mt19937_64`) từ thư viện `<random>` của C++ với giá trị khởi đầu là `seed`. Đây là thuật toán PRNG hiện đại có chu kỳ cực lớn (`2^19937 - 1`), phân bố rất đều và độc lập, được dùng để đối chiếu với LCG.

* **`for (int i = 0; i < N; i++)`**
  Vòng lặp chạy đúng `N` lần để tạo đủ `N` phần tử.

* **`result.push_back(generator());`**
  Mỗi lần gọi `generator()`, bộ sinh trả về một số nguyên `uint64_t` ngẫu nhiên mới (từ `0` đến `2^64 - 1`) và thêm vào cuối mảng `result`.

* **`return result;`**
  Trả về mảng dữ liệu chứa `N` số giả ngẫu nhiên để chuyển sang các hàm kiểm định thống kê (`chiSquareTest` và `serialPairsTest`).

### Độ phức tạp thuật toán
* **Thời gian:** `O(N)` — do vòng lặp thực hiện đúng `N` lần và mỗi lần gọi `generator()` đều tốn thời gian `O(1)`.
* **Không gian:** `O(N)` — do cần lưu trữ mảng `result` chứa `N` phần tử.

### Các hàm kiểm
## Kiểm định độ đồng đều Chi-square (`chiSquareTest`)

### Mã nguồn
```cpp
double chiSquareTest(const std::vector<uint64_t>& data, uint64_t m, int numBuckets) {
    if (data.size() < 1 || m < 1 || numBuckets < 1) {
        return -1.0;
    }
    std::vector<double> buckets(numBuckets, 0);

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
    double expected = (data.size() * 1.0) / numBuckets;
    for (int i = 0; i < numBuckets; i++) {
        double difference = buckets[i] - expected;
        chiSquare += (difference * difference) / expected;
    }
    return chiSquare;
}
```

### Giải thích chi tiết từng dòng

* **`double chiSquareTest(const std::vector<uint64_t>& data, uint64_t m, int numBuckets)`**
  Khai báo hàm trả về điểm thống kê Chi-square (`double`), nhận vào 3 tham số:
  * `const std::vector<uint64_t>& data`: Dãy số ngẫu nhiên cần kiểm định (truyền tham chiếu hằng `const &` để tránh sao chép mảng lớn và đảm bảo không sửa dữ liệu gốc).
  * `uint64_t m`: Giá trị chặn trên (*modulus*) của bộ sinh số.
  * `int numBuckets`: Số lượng khoảng (*bucket*) muốn chia để thống kê tần suất.

* **`if (data.size() < 1 || m < 1 || numBuckets < 1) return -1.0;`**
  Kiểm tra điều kiện biên: nếu dãy rỗng, `m` không hợp lệ hoặc số khoảng nhỏ hơn 1 thì trả về `-1.0` để báo lỗi, tránh phép chia cho 0.

* **`std::vector<double> buckets(numBuckets, 0);`**
  Khởi tạo mảng đếm gồm `numBuckets` ô, ban đầu tất cả đều bằng `0`, dùng để lưu số lượng phần tử rơi vào từng khoảng.

* **`for (int i = 0; i < data.size(); i++)`**
  Vòng lặp duyệt qua toàn bộ các số trong dãy `data` để phân loại chúng vào các ô tương ứng.
  * `double u = (x * 1.0) / m;`: Chuẩn hóa số nguyên `x` về số thực trong đoạn `[0, 1)`. Nhân `1.0` để ép kiểu sang `double`, tránh phép chia nguyên luôn ra `0`.
  * `int bucket = u * numBuckets;`: Ánh xạ giá trị `u` sang chỉ số ô từ `0` đến `numBuckets - 1`.
  * `if (bucket >= numBuckets) bucket = numBuckets - 1;`: Kẹp biên trên để phòng trường hợp sai số dấu phẩy động khiến `bucket` bằng đúng `numBuckets`, tránh lỗi tràn mảng.
  * `buckets[bucket]++;`: Tăng bộ đếm của ô tương ứng thêm `1`.

* **`double expected = (data.size() * 1.0) / numBuckets;`**
  Tính tần suất kỳ vọng (*Expected frequency*) cho mỗi ô. Nếu dãy số phân bố hoàn toàn đều, mỗi ô sẽ chứa một lượng phần tử xấp xỉ nhau.

* **`for (int i = 0; i < numBuckets; i++)`**
  Vòng lặp áp dụng công thức Chi-square trên từng ô: `sum((Observed - Expected)^2 / Expected)`.
  * `double difference = buckets[i] - expected;`: Độ lệch giữa số đếm thực tế và giá trị kỳ vọng.
  * `chiSquare += (difference * difference) / expected;`: Bình phương độ lệch, chia cho kỳ vọng rồi cộng dồn vào kết quả chung.

* **`return chiSquare;`**
  Trả về giá trị Chi-square cuối cùng để so sánh với giá trị tới hạn (`crit` ứng với bậc tự do `df = numBuckets - 1`). Nếu `chiSquare <= crit` thì dãy số đạt chuẩn phân bố đều (**PASS**), ngược lại là **FAIL**.
### Độ phức tạp thuật toán
* **Thời gian:** `O(N + k)` — với `N` là số lượng phần tử (`data.size()`) và `k` là số khoảng (`numBuckets`). Thường `N` lớn hơn nhiều so với `k` nên có thể xấp xỉ `O(N)`.
* **Không gian:** `O(k)` — do chỉ cần cấp phát mảng đếm `buckets` kích thước `numBuckets`.
## Kiểm định cặp liên tiếp Serial Pairs (`serialPairsTest`)

### Mã nguồn
```cpp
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
    double expected = (data.size() - 1.0) / totalBuckets;
    for (int i = 0; i < totalBuckets; i++) {
        double difference = buckets[i] - expected;
        chiSquare += (difference * difference) / expected;
    }
    return chiSquare;
}
```

### Giải thích chi tiết từng dòng

* **`double serialPairsTest(const std::vector<uint64_t>& data, uint64_t m, int numBuckets)`**
  Khai báo hàm trả về điểm thống kê Chi-square (`double`) cho bài kiểm định 2 chiều, nhận vào 3 tham số:
  * `const std::vector<uint64_t>& data`: Dãy số ngẫu nhiên cần kiểm định (truyền tham chiếu hằng `const &` để tránh sao chép mảng lớn và bảo vệ dữ liệu gốc).
  * `uint64_t m`: Giá trị chặn trên (*modulus*) của bộ sinh số.
  * `int numBuckets`: Số khoảng chia cho mỗi chiều của lưới thống kê.

* **`if (data.size() < 2 || m == 0 || numBuckets < 1) return -1.0;`**
  Kiểm tra điều kiện biên: nếu dãy có ít hơn 2 phần tử (không ghép được thành cặp nào), `m == 0` (tránh chia cho 0), hoặc `numBuckets < 1` thì trả về `-1.0` để báo lỗi.

* **`std::vector<long long> buckets(numBuckets * numBuckets, 0);`**
  Khởi tạo bảng đếm 2 chiều kích thước `numBuckets x numBuckets` được trải phẳng thành mảng 1 chiều dài `numBuckets * numBuckets`, ban đầu tất cả đều bằng `0`.

* **`for (size_t i = 0; i + 1 < data.size(); i++)`**
  Vòng lặp duyệt từng cặp số đứng cạnh nhau `(data[i], data[i + 1])`. Điều kiện `i + 1 < data.size()` đảm bảo chỉ số `i + 1` không vượt quá cuối mảng; tổng cộng có `N - 1` cặp được xét.
  * `int b1 = (data[i] * 1.0 / m) * numBuckets;`: Chuẩn hóa số trước về `[0, 1)` và ánh xạ sang chỉ số **hàng** `b1`.
  * `int b2 = (data[i + 1] * 1.0 / m) * numBuckets;`: Chuẩn hóa số sau về `[0, 1)` và ánh xạ sang chỉ số **cột** `b2`.
  * **Các dòng `if` kẹp biên (`0` đến `numBuckets - 1`):** Ngăn trường hợp sai số dấu phẩy động hoặc giá trị biên khiến `b1`, `b2` bị âm hoặc lớn hơn `numBuckets - 1`, giúp tránh lỗi tràn mảng.
  * `buckets[b1 * numBuckets + b2]++;`: Quy đổi tọa độ 2D `(b1, b2)` sang chỉ số 1D tương ứng và tăng bộ đếm của ô đó thêm `1`.

* **`int totalBuckets = numBuckets * numBuckets;`**
  Tổng số ô trên bảng thống kê 2 chiều (`k^2`).

* **`double expected = (data.size() - 1.0) / totalBuckets;`**
  Tính tần suất kỳ vọng (*Expected frequency*) cho mỗi ô khi `N - 1` cặp số phân bố hoàn toàn đều và độc lập vào `k^2` ô.

* **`for (int i = 0; i < totalBuckets; i++)`**
  Vòng lặp tính điểm Chi-square trên toàn bộ `k^2` ô theo công thức `sum((Observed - Expected)^2 / Expected)`:
  * `double difference = buckets[i] - expected;`: Độ lệch giữa số lần xuất hiện thực tế và kỳ vọng.
  * `chiSquare += (difference * difference) / expected;`: Bình phương độ lệch, chia cho kỳ vọng rồi cộng dồn vào kết quả cuối cùng.

* **`return chiSquare;`**
  Trả về giá trị Chi-square để so sánh với giá trị tới hạn (`crit` ứng với bậc tự do `df = numBuckets^2 - 1`). Nếu `chiSquare <= crit` thì các cặp số phân bố đều và độc lập (**PASS**), ngược lại là **FAIL**.

### Độ phức tạp thuật toán
* **Thời gian:** `O(N + k^2)` — với `N` là số lượng phần tử (`data.size()`) để duyệt các cặp số và `k` là `numBuckets` để duyệt `k^2` ô khi tính Chi-square.
* **Không gian:** `O(k^2)` — do cần cấp phát mảng `buckets` có kích thước `numBuckets * numBuckets`.

## Phần 2: Phân tích bất biến vòng lặp (Loop Invariant)

### 1. Hàm `generateLCG`
* **Vòng lặp:** `for (int i = 0; i < N; i++)`
* **Bất biến (Invariant):** Tại đầu mỗi lần lặp thứ `i` (`0 <= i <= N`):
  * Mảng `result` chứa chính xác `i` số giả ngẫu nhiên đã được sinh ra theo công thức hồi quy LCG.
  * Biến `currentnum` lưu giá trị của phần tử vừa sinh gần nhất (hoặc bằng hạt giống `x0` khi `i = 0`).
  * Với `i > 0`, mọi phần tử `result[j]` (với `0 <= j < i`) đều thỏa mãn điều kiện `0 <= result[j] < m`.
* **Chứng minh tính đúng đắn:**
  * *Khởi tạo (`i = 0`):* `result` rỗng (`0` phần tử) và `currentnum = x0`, bất biến đúng.
  * *Duy trì:* Ở bước lặp `i`, phép toán `(a * currentnum + c) % m` tạo ra số mới nằm trong `[0, m - 1]`, sau đó được thêm vào cuối `result` nên số phần tử tăng lên `i + 1`.
  * *Kết thúc (`i = N`):* Vòng lặp dừng, `result` chứa đủ `N` phần tử hợp lệ trong khoảng `[0, m - 1]`.

### 2. Hàm `generateModernPRNG`
* **Vòng lặp:** `for (int i = 0; i < N; i++)`
* **Bất biến (Invariant):** Tại đầu mỗi lần lặp thứ `i` (`0 <= i <= N`), mảng `result` chứa đúng `i` số nguyên không dấu 64-bit (`uint64_t`) được sinh ra bởi đối tượng `std::mt19937_64` từ hạt giống `seed`.
* **Chứng minh tính đúng đắn:**
  * *Khởi tạo (`i = 0`):* `result` rỗng (`0` phần tử), bất biến đúng.
  * *Duy trì:* Mỗi bước gọi `generator()` sinh thêm 1 số `uint64_t` và đưa vào `result`, giữ đúng số lượng `i + 1`.
  * *Kết thúc (`i = N`):* `result` chứa đủ `N` số ngẫu nhiên từ Mersenne Twister 64-bit.

### 3. Hàm `chiSquareTest`
* **Vòng lặp 1 (Đếm tần suất):** `for (int i = 0; i < data.size(); i++)`
  * **Bất biến (Invariant):** Tại đầu mỗi lần lặp thứ `i`, tổng giá trị đếm của tất cả các ô trong mảng `buckets` luôn bằng đúng `i`, và chỉ số ô `bucket` luôn nằm trong khoảng an toàn `[0, numBuckets - 1]`.
  * **Kết thúc (`i = data.size()`):** Toàn bộ `N` phần tử trong `data` đã được phân loại vào đúng ô tương ứng mà không xảy ra tràn mảng.
* **Vòng lặp 2 (Tính tổng Chi-square):** `for (int i = 0; i < numBuckets; i++)`
  * **Bất biến (Invariant):** Tại đầu mỗi lần lặp thứ `i`, biến `chiSquare` lưu đúng tổng các thành phần `(buckets[j] - expected)^2 / expected` của `i` ô đầu tiên (từ `j = 0` đến `i - 1`).
  * **Kết thúc (`i = numBuckets`):** `chiSquare` chứa tổng đầy đủ của cả `numBuckets` ô.

### 4. Hàm `serialPairsTest`
* **Vòng lặp 1 (Đếm tần suất cặp):** `for (size_t i = 0; i + 1 < data.size(); i++)`
  * **Bất biến (Invariant):** Tại đầu mỗi lần lặp thứ `i`, tổng giá trị đếm của tất cả các ô trong mảng `buckets` luôn bằng đúng `i` (tương ứng `i` cặp liên tiếp đã xét), và hai chỉ số `b1`, `b2` luôn nằm trong đoạn `[0, numBuckets - 1]`.
  * **Kết thúc (`i = data.size() - 1`):** Tất cả `N - 1` cặp số liên tiếp đã được đếm đầy đủ vào bảng `numBuckets x numBuckets` (chỉ số từ `0` đến `numBuckets * numBuckets - 1`) mà không vượt quá giới hạn mảng.
* **Vòng lặp 2 (Tính tổng Chi-square):** `for (int i = 0; i < totalBuckets; i++)`
  * **Bất biến (Invariant):** Tại đầu mỗi lần lặp thứ `i`, biến `chiSquare` lưu đúng tổng giá trị `(buckets[j] - expected)^2 / expected` của `i` ô đầu tiên trong bảng 2D đã trải phẳng.
  * **Kết thúc (`i = totalBuckets`):** `chiSquare` chứa giá trị kiểm định chính xác của toàn bộ `numBuckets^2` ô.

## Phần 3: Test output
* Mã nguồn: main.cpp
* Output:
1 4 1 4 1 4 
FAIL CHI-SQUARE
16668552215174154828 15684088468973760345 14458935525009338917 17069087732856008243 4665249168328654236 2506651028494935005 
PASS CHI-SQUARE
0 3 2 5 4 7 
PASS CHI-SQUARE

[TEST 1 - Hand-trace Week-1 serialPairsTest]
  raw data: 0 3 2 5 4 7 
  Raw LCG khop hand-trace: [0, 3, 2, 5, 4, 7]
  chi2 = 2.2 (ky vong = 2.2)
  crit(df=3, alpha = 0.05) ~ 7.775
  -> PASS

[TEST 2  Modern PRNG properties]
   2a. Determinism: cung seed -> cung chuoi
   2b. mean_norm = 0.502316 (ky vong ~ 0.5)

[TEST 3 - serialPairsTest N=10000, k=10 tren mt19937_64]
  chi2 = 101.96
  crit(df=99, alpha =0.05) ~ 123.223
  -> PASS

[TEST 4 - Edge cases]
[PASS] 4a. N <= 0 -> vector rong
[PASS] 4b. seed = 0 khong degenerate
[PASS] 4c. Input khong hop le -> -1.0

 [TEST 5 - LCG Knuth vs Modern PRNG (N=10000, k=10)]
  LCG Knuth   : chi2 = 109.721 -> PASS
  Modern PRNG : chi2 = 101.96 -> PASS
  crit(df=99, alpha = 0.05) ~ 123.223

=== TAT CA TEST TV2 (MSSV 25110021) PASS ===


### 4. Nhật ký sử dụng AI (AI Usage Log)
* **Công cụ sử dụng:** Gemini
* **Model:** 4 Hydrogen
* **Prompt 1:** "Giúp mình tạo khung code cho project"
* **Tóm tắt trả lời:** AI đã giúp nhóm hình thành được bộ khung code cho project
* **Prompt 2:** "Giải thích cài đặt Modern PRNG đối chứng & Serial/Pairs Test"
* **Tóm tắt trả lời:** 	
- Modern PRNG: dùng std::mt19937_64 (chu kỳ 2^19937-1, có sẵn C++11) hoặc xorshift32 (nhẹ, nhưng seed = 0 → degenerate, phải thay seed khác 0). Chuẩn hóa về `[0,1)` bằng cách chia cho 2^64(với mt19937_64) — không chia cho 2^32.
- 	Serial/Pairs Test:
	Duyệt cặp overlap (u_i,u_(i+1) ), số cặp = N-1(không phải N).
	Chia `[0,1)`thành kbin → k^2ô, mỗi ô expected = (N-1)/k^2.
	df=k^2-1(không phải k^2).
	Điều kiện hợp lệ: E≥5→ k≤√((N-1)/5). Với N=10000, chọn k=10(E≈100).
* **Prompt 3:** "Review code generateModernPRNG trả vector<uint64_t>"
* **Tóm tắt trả lời:** AI đã chỉ ra lỗi và đưa ra khuyến nghị về phần còn thiếu sót của code
* **Prompt 4:** "Review serialPairsTest — tại sao chạy main bị sai lệch?"
* **Tóm tắt trả lời:** AI tìm ra được bug và đã đưa ra giải pháp cho nhóm
* **Prompt 5:** "Main flow: kiểm định thế nào cho ổn định?"
* **Tóm tắt trả lời:** AI đã đưa ra 3 tầng test bao gồm hand trace, edge cases và statiscal kèm với các tham số chuẩn và bảng ngưỡng 
* **Prompt 6:** "serialPairsTest trả raw chiSquare (không trả pass/crit) — main chạy ổn không?"
* **Tóm tắt trả lời:** ổn — cùng convention TV1 (chiSquareTest cũng trả double, main tự so crit).
* **Prompt 7:** "Giải thích bản chất của thuật toán LCG và những gì cần để viết ra được hàm generateLCG":
* **Tóm tắt trả lời:** AI đã giải thích bản chất, cách hoạt động và chỉ ra cách để viết hàm generateLCG 
* **Prompt 8:** "Test Chi-Square là gì, cần gì, hoạt động ra sao và cần gì để cấu tạo nên hàm"
* **Tóm tắt trả lời:** Giải thích bản chất và cách hoạt động để giúp nhóm viết được hàm chiSquareTest

