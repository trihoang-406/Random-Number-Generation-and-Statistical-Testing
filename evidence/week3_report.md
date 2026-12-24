# Báo Cáo Tiến Độ Tuần 3 (Week 3 Report)
**Đề tài (Project Topic):** Random Number Generation and Statistical Testing  
**Môn học:** Cấu trúc dữ liệu và Giải thuật (DASA240179E_01FIE)  
**GVHD:** Huỳnh Xuân Phụng  
**Thành viên nhóm:**
- Thành viên 1: Hoàng Trần Minh Trí – MSSV: 25110068
- Thành viên 2: Trần Trương Trung Hiếu – MSSV: 25110021  

---

## Phần 0: Thông Tin Repository, Commit & Công Việc Tuần 3

### 1. Liên kết GitHub & Lịch sử Commit Tuần 3
- **Link Repository:** https://github.com/trihoang-406/Random-Number-Generation-and-Statistical-Testing
- **Thư mục bằng chứng (Evidence):** `evidence/`
- **Danh sách Commit trong Tuần 3:**
  - `42260ef`: Thêm bộ tham số RANDU để làm đầu vào đối kháng
  - `31469d1`: Thêm benchmark bao gồm bộ đếm thời gian `<chrono>` để phân tích O(N).
  - `b9381b8`: Thêm hàm in dữ liệu tần suất buckets để vẽ histogram, theo dõi số lượng phần tử rơi vào từng bucket
  - `a2b1dc6`: Rà soát và sửa các lỗi tham số ngưỡng `crit` trong `main.cpp`.
  - `[hash_commit_4]`: Thêm histogram (biểu đồ phân phối đầu ra) vào evidence + hoàn thiện báo cáo Tuần 3.


### 2. Công việc đã làm & Số giờ thực hiện của từng thành viên (Tuần 3)
- **Thành viên 1 – Hoàng Trần Minh Trí (MSSV: 25110068) – Tổng thời gian: 6 giờ (Thứ 2: 0 giờ, Thứ 3: 30p, Thứ 4: 30p, Thứ 5: 5 giờ )
  - Rà soát và sửa các lỗi tham số/ngưỡng `crit` trong `main.cpp` (tách riêng `crit` với `df = k - 1` và `critSerial` với `df = k^2 - 1`).
  - Kiểm chứng lại toàn bộ 5 tầng test (hand-trace Tuần 1, determinism/mean của `mt19937_64`, `serialPairsTest` `N=10,000`, edge cases, đối chứng LCG Knuth vs Modern PRNG).  
  - Triển khai và thu thập số liệu benchmark `O(N)` trên các cỡ mẫu lớn.
  - Tham gia phân tích kết quả thực nghiệm, nhận xét sự đánh đổi giữa tốc độ và chất lượng ngẫu nhiên.
- **Thành viên 2 – Trần Trương Trung Hiếu (MSSV: 25110021) – Tổng thời gian: 8 giờ (Thứ 2: 4 giờ, Thứ )
  - Tham gia phân tích kết quả thực nghiệm, nhận xét sự đánh đổi giữa tốc độ và chất lượng ngẫu nhiên.
  - Triển khai khối kiểm thử đối chứng bộ tham số xấu RANDU và bổ sung phần xuất dữ liệu tần suất 16 buckets.
  - Vẽ biểu đồ Histogram so sánh phân phối đầu ra, tổng hợp bằng chứng vào `evidence/` và viết báo cáo Tuần 3.
---

## Phần 1: Sửa Lỗi Kiểm Định & Hoàn Thiện Kịch Bản Thực Nghiệm (`main.cpp`)

Trong Tuần 3, nhóm giữ nguyên 4 hàm lõi ở `generators.cpp` và `stat_tests.cpp` đã chứng minh tính đúng đắn ở Tuần 2, đồng thời chuẩn hóa lại `main.cpp` để giải quyết triệt để các lỗi logic khi so sánh ngưỡng thống kê:

1. **Tách riêng bậc tự do (`df`) cho Chi-Square và Serial Pairs:**
   - Với `chiSquareTest` (`k` buckets): sử dụng `crit = getCriticalValue(k - 1)`.
   - Với `serialPairsTest` (bảng 2 chiều `k x k` ô): sử dụng `critSerial = getCriticalValue(k * k - 1)`.
   - Khắc phục lỗi ở test đầu tiên (`lcgdata1` với `N=6, k=2`) khi trước đó lấy kết quả `serialPairsTest` (`df = 3`) so sánh nhầm với `crit` (`df = 1`) dẫn đến báo `FAILED` oan.
2. **Đồng bộ tham số `m` và số buckets:**
   - Sửa test `lcgdata2` (mục 3 báo cáo Tuần 1) truyền đúng `m = 8` (thay vì `6`) và dùng `critSerial2` với `df = 3`.
   - Sửa khối **RANDU** sao cho `critSerialRANDU = getCriticalValue(4 * 4 - 1)` (`df = 15`), khớp với lời gọi `serialPairsTest(lcgdataRANDU, 16, 4)`.

## Phần 2: Phân Tích Độ Phức Tạp Thực Nghiệm `O(N)` (Benchmark)

### 1. Bảng số liệu đo thời gian thực thi (đơn vị: ms)
Chạy đo bằng `std::chrono::high_resolution_clock` qua 4 mốc kích thước `N`:

| `N` | LCG Knuth (`ms`) | `mt19937_64` (`ms`) | Chi-Square Test (`ms`) | Serial Pairs Test (`ms`) |
|---:|---:|---:|---:|---:|
| `1,000` | `0.0275` | `0.0450` | `0.0129` | `0.0186` |
| `10,000` | `0.1851` | `0.4657` | `0.2221` | `0.2552` |
| `100,000` | `1.7129` | `3.7206` | `1.3843` | `1.6258` |
| `1,000,000` | `15.8206` | `35.9470` | `13.9719` | `17.1669` |

### 2. Nhận xét độ phức tạp & Đánh đổi hiệu năng
- Khi `N` tăng gấp **10 lần** (từ `10^4 -> 10^5 -> 10^6`), thời gian chạy của cả 4 hàm đều tăng xấp xỉ **9–10 lần** (tạo thành đường thẳng trên đồ thị log-log). Điều này khớp hoàn toàn với phân tích lý thuyết **`O(N)`** đã trình bày ở Tuần 2.
- **LCG Knuth** chạy nhanh hơn **`mt19937_64`** khoảng **2.2–2.3 lần** (ở `N = 10^6`: `15.82 ms` so với `35.95 ms`) do chỉ thực hiện một phép nhân, cộng và chia dư đơn giản trên biến 64-bit, trong khi `mt19937_64` phải duy trì và cập nhật mảng trạng thái lớn (chu kỳ `2^19937 - 1`).

---

## Phần 3: Bằng Chứng Thực Nghiệm & Trực Quan Hóa (Evidence)

### 1. Biểu đồ Histogram so sánh phân phối đầu ra (`N = 10,000, k = 16`)
![So sánh phân phối đầu ra dạng Histogram của 3 bộ sinh PRNG](evidence/histogram_comparison.png)
*Hình 1: Biểu đồ tần suất phân phối đầu ra (Histogram) của LCG Knuth, `mt19937_64` và RANDU với `N = 10,000` và `k = 16` buckets.*

### 2. Dữ liệu tần suất thô trích xuất trực tiếp từ `main.cpp`
```text
[HISTOGRAM DATA - N=10000, k=16]
LCG_Knuth: 623 619 640 673 623 571 603 595 647 669 642 642 617 605 643 588
MT64:      622 600 621 633 610 595 631 666 636 573 650 664 638 618 629 614
RANDU:     0 0 0 0 0 0 1 0 0 0 9999 0 0 0 0 0
```

### 3. Nhận xét phân phối đầu ra
Với `N = 10,000` và `k = 16` buckets, tần suất kỳ vọng lý tưởng cho mỗi bucket là `E = N / k = 625`:
- **LCG Knuth (32-bit):** Các giá trị tần suất dao động từ `571` đến `673`, phân bố đều và bám sát đường kỳ vọng `E = 625` -> **PASS** kiểm định thống kê.
- **`mt19937_64` (Modern PRNG):** Các giá trị tần suất dao động từ `573` đến `666`, độ đồng đều cao và ổn định -> **PASS** kiểm định thống kê.
- **RANDU (bộ tham số suy biến `a=4, c=2, m=16`):** Có tới **`9,999 / 10,000`** phần tử dồn vào duy nhất bucket 10 và `1` phần tử ở bucket 6; toàn bộ 14 bucket còn lại bằng `0`. Biểu đồ cho thấy trực quan sự suy biến chu kỳ cực ngắn, giải thích rõ vì sao bộ sinh này bị **FAIL** trong cả `chiSquareTest` và `serialPairsTest`.

### 4. Kết quả chạy kiểm thử tổng thể (`main.cpp`)
- `TEST 1` (Hand-trace Week-1 `serialPairsTest`): **PASS** (`chi2 = 2.2`, `crit(df=3) ~ 7.775`).
- `TEST 2` (Modern PRNG determinism & mean): **PASS** (`mean_norm ≈ 0.5023`).
- `TEST 3` (`serialPairsTest` `N=10,000, k=10` trên `mt19937_64`): **PASS**.
- `TEST 4` (Edge cases: `N <= 0`, `seed = 0`, input không hợp lệ trả `-1.0`): **PASS**.
- `TEST 5` (Đối chứng LCG Knuth vs Modern PRNG): **PASS**.
- `RANDU TEST` (bộ tham số suy biến): **FAILED** (đúng như kỳ vọng để chứng minh bộ kiểm định phát hiện được PRNG kém chất lượng).

---

## Phần 4: Nhật Ký Sử Dụng AI (AI Usage Log)
- **Công cụ sử dụng:** Gemini
- **Model:** 4 Hydrogen
- **Prompt 1:** *"sao cũng random mà lại fail pair test"* (kèm ảnh chụp terminal)
  - **Tóm tắt trả lời:** AI chỉ ra 2 nguyên nhân: (1) dùng nhầm `crit` của `df = 1` để so với `serialPairsTest` (`df = 3`), và (2) cỡ mẫu `N = 6` quá nhỏ để kiểm định Chi-Square ổn định.
- **Prompt 2:** Gửi toàn bộ mã nguồn `main.cpp` nhờ rà soát lỗi logic.
  - **Tóm tắt trả lời:** AI phát hiện 4 lỗi tham số/biến (`resultSerialPairs1 > -1`, `result1 <= critSerial`, tham số `m=6` thay vì `8` ở `lcgdata2`, và `df` của khối RANDU). Nhóm đã sửa toàn bộ và kiểm chứng lại.
- **Prompt 3:** *"đồ thị so sánh phân phối đầu ra là gì vậy"* & yêu cầu code xuất tần suất 16 buckets.
  - **Tóm tắt trả lời:** AI giải thích cấu trúc biểu đồ Histogram và cung cấp đoạn code gom 10,000 số thành mảng tần suất 16 buckets để chạy thực tế.
- **Prompt 4:** *"vẽ đồ thị thế nào vậy"* (chỉ cần Histogram).
  - **Tóm tắt trả lời:** AI cung cấp script Python (`matplotlib`) chạy trên Google Colab với dữ liệu tần suất thật của nhóm để xuất ảnh Histogram đưa vào `evidence/`.