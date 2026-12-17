# Báo Cáo Tiến Độ Tuần 1 (Week 1 Report)
**Đề tài (Project Topic):** Random Number Generation and Statistical Testing  
**Môn học:** Cấu trúc dữ liệu và Giải thuật (DASA240179E_01FIE)  
**GVHD:** Huỳnh Xuân Phụng  
**Thành viên nhóm:**
- Thành viên 1: Hoàng Trần Minh Trí – MSSV: 25110068
- Thành viên 2: Trần Trương Trung Hiếu – MSSV: 25110021  
## Phần 0: Thông Tin Repository, Commit & Công Việc Tuần 1

### 1. Liên kết GitHub & Lịch sử Commit Tuần 1
- **Link Repository:** https://github.com/trihoang-406/Random-Number-Generation-and-Statistical-Testing
- **Thư mục bằng chứng (Evidence):** `evidence/`
- **Danh sách Commit trong Tuần 1:**
  - `f0d5f34` (`Initial commit`): Khởi tạo repository và file `README.md`.
  - `[Điền mã commit 7 ký tự sau khi upload]` (`Add week 1 report & evidence`): Tạo thư mục `evidence/`, cập nhật báo cáo chi tiết Tuần 1, AI Usage Log và ảnh bằng chứng tính tay.

### 2. Công việc đã làm & Số giờ thực hiện của từng thành viên (Tuần 1)
- **Thành viên 1 – Hoàng Trần Minh Trí (MSSV: 25110068) – Tổng thời gian: 2 giờ**
  - Khởi tạo GitHub Repository, thiết lập cấu trúc thư mục `evidence/` và mời cộng tác viên.
  - Phân tích đề bài từ tài liệu TAOCP Vol. 2 Ch. 3, xác định hướng tiếp cận thuật toán (LCG, Modern PRNG) và đề xuất cấu trúc dữ liệu (`std::vector`, bảng đếm tần suất).
  - Thiết kế và tính tay ví dụ kiểm chứng 6 phần tử cho LCG và bài kiểm định Chi-Square (`a=5, c=3, m=8`).
  - Lập kế hoạch kiểm thử 4 nhóm kịch bản (Test Plan) và thực hiện ví dụ tự chạy tay cá nhân (Individual Teach-Back).
- **Thành viên 2 – Trần Trương Trung Hiếu (MSSV: 25110021) – Tổng thời gian: 3 giờ**
  - Tham gia repository, rà soát và kiểm tra chéo các phép tính trong bảng chạy tay (Hand-trace) và công thức kiểm định thống kê.
  - Thực hiện đối chiếu đề cương môn học (Syllabus Mapping) và tổng hợp nhật ký sử dụng AI (AI Usage Log).
  - Thực hiện ví dụ tự chạy tay cá nhân kiểm tra chu kỳ đầy đủ và tính độc lập của các cặp số liên tiếp (`a=5, c=1, m=8`) cho phần Individual Teach-Back.
  - Hoàn thiện định dạng báo cáo Markdown và chuẩn bị kế hoạch phân chia module code C++ cho Tuần 2.

### 3. Kế hoạch triển khai Tuần 2 (Week 2 Plan – Core Implementation)
Bám sát đúng trọng tâm Rubric Tuần 2 (*Core implementation*), nhóm tinh gọn khối lượng lập trình để tập trung vào độ chính xác của thuật toán cốt lõi, kiểm thử đối chiếu và giải thích chi tiết (dành phần Serial/Pairs Test, benchmark dữ liệu lớn và vẽ biểu đồ cho Tuần 3):

1. **Cài đặt thuật toán & cấu trúc dữ liệu cốt lõi (Core algorithm/structure running):**
   - **Thành viên 1 (Hoàng Trần Minh Trí):** Cài đặt bộ sinh số LCG (`lcg_generate`) sử dụng `uint64_t` chống tràn bit, chuẩn hóa về đoạn `[0, 1)` lưu vào `std::vector<double>`, và viết hàm kiểm định độ đồng đều **Chi-Square Uniformity Test** dùng mảng đếm tần suất `std::vector<int>`.
   - **Thành viên 2 (Trần Trương Trung Hiếu):** Cài đặt hàm gọi bộ sinh số hiện đại đối chứng (**Modern PRNG** dùng `std::mt19937` hoặc `xorshift32`), xử lý các trường hợp biên cơ bản (`N <= 0`, `m <= 0`, hạt giống `seed = 0`) và ghép luồng chạy chính trong `main.cpp`.
2. **Kiểm thử đơn vị đối chiếu tính tay (Unit tests reproducing Week-1 hand trace):**
   - Viết bộ unit test (sử dụng `assert` hoặc hàm kiểm tra tự động) chạy lại đúng ví dụ tính tay 6 phần tử ở Tuần 1 (`a = 5, c = 3, m = 8, X0 = 1, N = 6`), xác nhận chương trình xuất ra chính xác dãy `[0.000, 0.375, 0.250, 0.625, 0.500, 0.875]` và điểm thống kê `Chi-Square = 0.0` (PASS).
3. **Bản nháp phân tích độ phức tạp (First complexity derivation draft):**
   - Hoàn thành bản nháp phân tích độ phức tạp thời gian `O(N)` cho thao tác sinh chuỗi và đếm tần suất vào giỏ, cùng độ phức tạp không gian `O(N + k)` của mảng lưu trữ.
4. **Rà soát & ghi nhận sai sót của AI (AI error/change log):**
   - Kiểm tra chéo toàn bộ code C++ do AI hỗ trợ và ghi nhận lại ít nhất 1 chỗ AI viết sai/thiếu sót (ví dụ: AI quên ép kiểu `static_cast<double>` khi chia `X[n] / m` gây ra lỗi chia lấy nguyên toàn ra `0.0`, hoặc AI xếp nhầm `rand()` vào nhóm Modern PRNG) kèm cách nhóm phát hiện và sửa lỗi.
## Phần 1: Nội Dung Chung Của Nhóm (Required Evidence)
### 1. Phát biểu lại bài toán (Problem Restated in Own Words)
Đối với đề tài này và dựa vào câu nói nổi tiếng của Donald Knuth:"Các số ngẫu nhiên không nên được tạo ra bằng một phương pháp chọn ngẫu nhiên", nhóm hiểu rằng đề tài yêu cầu nhóm cài đặt và đánh giá chất lượng của bộ sinh số giả ngẫu nhiên (PRNG) thay vì phụ thuộc mù quáng vào các hàm có sẵn. Cụ thể, hệ thống cần giải quyết 3 mục tiêu cốt lõi:
1. **Tự xây dựng bộ sinh số LCG (Linear Congruential Generator):** Cài đặt thuật toán LCG(linear congruential generator) với bộ tham số tự chọn có cơ sở toán học (số chia m, số nhân a, số cộng c) để tạo ra dãy số giả ngẫu nhiên từ một hạt giống ban đầu (seed).
2. **Kiểm định thống kê & So sánh với Modern PRNG:** Cài đặt tối thiểu 2 bài kiểm định từ bộ tiêu chuẩn của Knuth (nhóm chọn Chi-Square Uniformity Test và Serial/Pairs Test) để chấm điểm chất lượng cho cả LCG của nhóm lẫn một bộ sinh số hiện đại (nhóm chọn Mersenne Twister hoặc Xorshift), từ đó kết luận bộ nào đạt chuẩn (Pass) ở mức ý nghĩa alpha(hay còn gọi là ngưỡng sai số) do nhóm tự chọn (alpha = 0.05).
3. **Phân tích nhược điểm & Trực quan hóa:** Chứng minh thực nghiệm các điểm yếu của LCG khi chọn tham số kém (chu kỳ ngắn - short period, cấu trúc mạng lưới - lattice structure) thông qua số liệu chu kỳ và biểu đồ phân tán (Scatter plot) của các cặp số liên tiếp (x[i], x[i+1]).

### 2. Hướng tiếp cận & Cấu trúc dữ liệu (Chosen Approach & Data Structures)

#### A. Hướng tiếp cận thuật toán
* **Bộ sinh số LCG:** Sử dụng công thức truy hồi `X[n+1] = (a * X[n] + c) mod m`, sau đó chuẩn hóa về đoạn `[0, 1)` bằng phép chia `U[n] = X[n] / m` để đồng nhất dữ liệu đầu vào với bộ sinh số hiện đại. Nhóm sẽ thử nghiệm cả bộ tham số chuẩn của Knuth (đạt chu kỳ tối đa m) và một bộ tham số kém để làm rõ hiện tượng suy biến chu kỳ và cấu trúc mạng lưới.
* **Bộ sinh số hiện đại đối chứng (Modern PRNG):** Sử dụng thuật toán Xorshift (hoặc mersenne twister có sẵn trong C++) làm chuẩn đối chiếu về tốc độ, độ đồng đều và tính độc lập.
* **Hai bài kiểm định thống kê (ở mức ý nghĩa alpha = 0.05):**
  1. **Chi-Square Uniformity Test:** Chia đoạn `[0, 1)` thành k giỏ (bins) bằng nhau, đếm tần suất thực tế O[i] so với kỳ vọng E = N / k để kiểm tra độ phân phối đều.
  2. **Serial / Pairs Test:** Gom các cặp số liên tiếp `(U[i], U[i+1])` vào lưới ô vuông k x k (tổng cộng k^2 ô) để kiểm tra xem các số liên tiếp có độc lập với nhau hay bị dính chùm theo quy luật đường thẳng.

#### B. Cấu trúc dữ liệu & Lý do lựa chọn (Justification)
* **Mảng động 1 chiều (`std::vector<double>`):** Dùng để lưu trữ chuỗi N số ngẫu nhiên đã chuẩn hóa. Cấu trúc này cấp phát bộ nhớ liên tục, cho phép truy xuất ngẫu nhiên từng phần tử và từng cặp phần tử liên tiếp `(U[i], U[i+1])` với độ phức tạp O(1), đồng thời dễ dàng mở rộng khi chạy dữ liệu lớn (N = 100.000).
* **Mảng đếm tần suất (`std::vector<int>`):** Dùng làm bảng đếm trực tiếp (Direct-Address Table) kích thước k (cho Chi-Square) và k * k (cho Serial Test). Nhờ ánh xạ trực tiếp giá trị số thực vào chỉ số giỏ qua công thức `index = floor(U[i] * k)`, thời gian thống kê toàn bộ N phần tử chỉ mất O(N) thay vì phải tìm kiếm hay sắp xếp lại dữ liệu.
* **Kiểu số nguyên không dấu 64-bit (`uint64_t` / `unsigned long long`):** Dùng trong phép tính trung gian `a * X[n] + c` của LCG để ngăn chặn triệt để lỗi tràn số (integer overflow) khi m = 2^32.

### 3. Ví dụ chạy tay nhỏ (Hand Trace Example: 6 phần tử)
Để kiểm chứng thuật toán trước khi lập trình, nhóm thực hiện tính tay trên bộ tham số nhỏ: a = 5, c = 3, m = 8, hạt giống ban đầu X0 = 1, số lượng phần tử N = 6.

#### Bước 1: Sinh 6 phần tử bằng công thức X[n+1] = (5 * X[n] + 3) mod 8 và chuẩn hóa U[n] = X[n] / 8

| Bước (n) | X[n] | Phép tính (5 * X[n] + 3) mod 8 | X[n+1] (Số mới) | Chuẩn hóa U = X[n+1] / 8 | Giỏ Chi-Square (k = 2 bucket: `[0, 0.5)` và `[0.5, 1)`) |
| :-------:| :---:| :----------------------------: | :---: | :---: |:--------:|
|    1     |   1  | (5 * 1 + 3) mod 8 = 8 mod 8    |   0   | 0.000 | Bucket 0 |
|    2     |   0  | (5 * 0 + 3) mod 8 = 3 mod 8    |   3   | 0.375 | Bucket 0 |
|    3     |   3  | (5 * 3 + 3) mod 8 = 18 mod 8   |   2   | 0.250 | Bucket 0 |
|    4     |   2  | (5 * 2 + 3) mod 8 = 13 mod 8   |   5   | 0.625 | Bucket 1 |
|    5     |   5  | (5 * 5 + 3) mod 8 = 28 mod 8   |   4   | 0.500 | Bucket 1 |
|    6     |   4  | (5 * 4 + 3) mod 8 = 23 mod 8   |   7   | 0.875 | Bucket 1 |

* **Dãy số nguyên thu được:** `[0, 3, 2, 5, 4, 7]`
* **Dãy số chuẩn hóa thu được:** `[0.000, 0.375, 0.250, 0.625, 0.500, 0.875]`

#### Bước 2: Tính tay kiểm định Chi-Square (k = 2 giỏ)
* Số phần tử kỳ vọng mỗi giỏ: `E = N / k = 6 / 2 = 3`.
* Tần suất thực tế đếm được: Giỏ 0 có `O[0] = 3` số (`0.000, 0.375, 0.250`); Giỏ 1 có `O[1] = 3` số (`0.625, 0.500, 0.875`).
* Giá trị thống kê Chi-Square: `X^2 = (3 - 3)^2 / 3 + (3 - 3)^2 / 3 = 0.0`.
* Tại mức ý nghĩa `alpha = 0.05` (bậc tự do df = 1, ngưỡng tới hạn = `3.841`), vì `0.0 <= 3.841` nên dãy số **PASS** về độ phân phối đều.

### 4. Kế hoạch kiểm thử (Test Plan)
Nhóm thiết kế 4 nhóm kịch bản kiểm thử cho các tuần tiếp theo (bám sát yêu cầu *Minimum test cases*):
1. **Hand-trace verification (Kiểm thử đối chiếu tính tay):** Chạy code C++ với đúng bộ tham số nhỏ ở Mục 3 (`a=5, c=3, m=8, X0=1, N=6`) và đối chiếu tự động để đảm bảo kết quả xuất ra khớp 100% với bảng tính tay.
2. **Large-scale & Comparative benchmark (Dữ liệu lớn & Đối chứng):** Chạy cả **LCG chuẩn Knuth** (`a = 1664525, c = 1013904223, m = 2^32`) và **Modern PRNG (`std::mt19937`)** với N = 10.000 và N = 100.000 phần tử; đo thời gian chạy, điểm Chi-Square, điểm Serial/Pairs test ở mức ý nghĩa alpha = 0.05 và xuất tọa độ `(U[i], U[i+1])` ra file CSV để vẽ Scatter Plot.
3. **Weak LCG / Adversarial parameter test (Kiểm thử tham số kém):** Chạy LCG với tham số chọn kém (ví dụ `a = 4, c = 2, m = 16` hoặc tham số RANDU nổi tiếng bị lỗi mặt phẳng) để chứng minh chu kỳ bị rút ngắn và biểu đồ Scatter Plot xuất hiện rõ các đường thẳng mạng lưới (lattice structure), dẫn đến đánh trượt (FAIL) bài Serial Test.
4. **Edge cases (Các trường hợp biên):** Kiểm tra chương trình khi N = 0 (mảng rỗng), N = 1 (không đủ tạo cặp cho Serial Test), tham số m <= 0, hoặc trường hợp suy biến `a = 0` tạo ra dãy toàn số trùng nhau.

### 5. Đối chiếu đề cương môn học (Syllabus Mapping)
* **Phân tích độ phức tạp thuật toán (Algorithm Complexity Analysis):** Phân tích thời gian sinh N số là O(N), thời gian chạy Chi-Square và Serial Test là O(N), không gian lưu trữ O(N + k^2); đồng thời chứng minh lý thuyết chu kỳ cực đại của LCG theo định lý Hull-Dobell trong sách Knuth.
* **Mảng và Vector (Arrays & `std::vector`):** Quản lý tập mẫu dữ liệu lớn và truy xuất chỉ số O(1).
* **Kỹ thuật ánh xạ trực tiếp / Bảng băm (Direct-Address Table / Bucketing):** Ánh xạ số thực vào các giỏ thống kê 1 chiều và lưới 2 chiều để đếm tần suất trong thời gian tuyến tính.

### 6. Nhật ký sử dụng AI (AI Usage Log)
* **Công cụ sử dụng:** Gemini
* **Model:** 4 Hydrogen
* **Prompt 1:** *"Giải thích rõ về đề tài đồ án cuối kì cùng những yêu cầu mà đề tài đưa ra"*
  * **Tóm tắt câu trả lời của AI:** Phân tích toàn bộ đề tài thành 5 yêu cầu kỹ thuật (tự cài đặt LCG có giải thích tham số, chọn Modern PRNG đối chứng, cài đặt tối thiểu 2 bài kiểm định của Knuth, báo cáo chỉ số thống kê/p-value kèm kết luận Pass/Fail theo mức ý nghĩa alpha, và chứng minh nhược điểm của LCG tham số kém) cùng 3 nhóm sản phẩm nộp (mã nguồn, báo cáo viết kèm Self-Explanation/Scatter plot, và sẵn sàng bảo vệ trực tiếp). Ngoài ra gợi ý cấu trúc chia mã nguồn C++ thành 4 module độc lập (generators, stat_tests, experiments, main) để dễ phối hợp nhóm 2 người.
* **Prompt 2:** *"LCG là gì, bản chất và công thức tính toán ra sao"*
  * **Tóm tắt câu trả lời của AI:** Giải thích LCG (Linear Congruential Generator) là thuật toán sinh số giả ngẫu nhiên dựa trên quan hệ đồng dư tuyến tính với công thức truy hồi X[n+1] = (a * X[n] + c) mod m, trong đó chất lượng và độ dài chu kỳ (tối đa bằng m) phụ thuộc hoàn toàn vào việc lựa chọn bộ 3 tham số: số nhân (a), số cộng (c) và số chia (m).
* **Prompt 3:** *"Xorshift hoạt động ra sao? và language's built-in PRNG có những thuật toán nào?"*
  * **Tóm tắt câu trả lời của AI:** Giải thích Xorshift là thuật toán Modern PRNG tốc độ cao, tạo số ngẫu nhiên bằng cách xáo trộn các bit thông qua 3 phép dịch bit (<<, >>) và phép XOR (^) liên tiếp với chu kỳ 2^32 - 1. Đồng thời liệt kê các bộ sinh số tích hợp sẵn trong ngôn ngữ lập trình: C++ có rand() (bản chất là LCG đời cũ), std::minstd_rand (LCG chuẩn hóa) và std::mt19937 (Mersenne Twister - chuẩn Modern PRNG); Python dùng Mersenne Twister; JavaScript dùng Xorshift128+.
* **Prompt 4:** *"Phân tích mối liên hệ giữa thuật toán trong sách TAOCP Vol. 2 Ch. 3 của Donald Knuth với đề tài Random Number Generation and Statistical Testing."*
  * **Tóm tắt câu trả lời của AI:** Làm rõ cơ sở lý thuyết của đồ án đều bắt nguồn từ Chương 3, Tập 2 bộ sách The Art of Computer Programming của Donald Knuth — nơi đặt nền móng toán học cho bộ sinh LCG (định lý Hull-Dobell về chu kỳ cực đại), chỉ ra cấu trúc mạng lưới (lattice structure) khi chọn tham số kém, và hệ thống hóa bộ bài kiểm định thực nghiệm (Chi-Square Test, Serial/Pairs Test) để đánh giá chất lượng dãy số ngẫu nhiên.
* **Prompt 5:** *"Giải thích Chi-Square là gì"*
  * **Tóm tắt câu trả lời của AI:** Giải thích Chi-Square là bài kiểm định độ đồng đều (Uniformity) hoạt động bằng cách chia miền giá trị [0, 1) thành k khoảng bằng nhau (gọi là các giỏ/bins), đếm tần suất thực tế O[i] rơi vào từng giỏ so với tần suất kỳ vọng lý tưởng E = N / k, sau đó tính tổng độ lệch bình phương chuẩn hóa; giá trị Chi-Square càng gần 0 thì dãy số phân phối càng đều.
* **Prompt 6:** *"Giải thích ý nghĩa của mức ý nghĩa alpha trong kiểm định thống kê Chi-Square và cách áp dụng vào code C++ để kết luận Pass/Fail."*
  * **Tóm tắt câu trả lời của AI:** Giải thích mức ý nghĩa alpha (thường chọn alpha = 0.05) là ngưỡng sai số tối đa chấp nhận được đóng vai trò làm điểm sàn đánh giá. Trong code C++, chương trình kết luận PASS nếu p-value >= alpha (hoặc giá trị thống kê Chi-Square nhỏ hơn ngưỡng tới hạn tra bảng), ngược lại kết luận FAIL nếu độ lệch vượt quá ngưỡng cho phép.
* **Prompt 7:** *"Gợi ý cách thiết kế ví dụ hand-trace nhỏ cho LCG và kiểm định Chi-Square để kiểm chứng thuật toán trước khi viết code."*
  * **Tóm tắt câu trả lời của AI:** Đề xuất bộ tham số nhỏ dễ tính tay (a = 5, c = 3, m = 8, hạt giống X0 = 1, N = 6 phần tử) để lập bảng từng bước từ sinh số nguyên X[n], chuẩn hóa về U[n] = X[n] / 8, phân loại vào k = 2 giỏ cho đến tính ra chỉ số Chi-Square = 0.0 (PASS), giúp đối chiếu tính đúng đắn của thuật toán trước khi cài đặt trên máy.

## Phần 2: Tự Trình Bày Cá Nhân (Individual Teach-Back Focus)

### Thành viên 1: Hoàng Trần Minh Trí – MSSV:25110068
* **Ví dụ tự chạy tay (5–8 phần tử):**
  * Chọn bộ tham số `a = 3, c = 1, m = 7`, hạt giống `X0 = 2`, sinh N = 6 phần tử theo công thức `X[n+1] = (3 * X[n] + 1) mod 7`:
    1. `X1 = (3*2 + 1) mod 7 = 0`
    2. `X2 = (3*0 + 1) mod 7 = 1`
    3. `X3 = (3*1 + 1) mod 7 = 4`
    4. `X4 = (3*4 + 1) mod 7 = 6`
    5. `X5 = (3*6 + 1) mod 7 = 5`
    6. `X6 = (3*5 + 1) mod 7 = 2` (quay lại đúng hạt giống ban đầu, chu kỳ = 6).
  * **Kiểm tra cặp liên tiếp (Serial Pairs):** Các cặp số thu được là `(0,1), (1,4), (4,6), (6,5), (5,2)`. Tất cả 5 cặp đều khác nhau hoàn toàn, không có cặp nào bị lặp lại trong 1 chu kỳ.
* **Giải thích sự phù hợp của thuật toán & cấu trúc dữ liệu:** Việc sử dụng kiểu `uint64_t` cho phép nhân trong LCG đảm bảo không bị tràn bit trước khi chia lấy dư. Lưu trữ chuỗi số bằng `std::vector<double>` giúp truyền dữ liệu qua lại giữa hàm sinh số và các hàm kiểm định mà không tốn chi phí sao chép bộ nhớ (khi truyền bằng tham chiếu hằng `const std::vector<double>&`).
* **Các chủ đề trong đề cương DSA cần dùng cho phần việc cá nhân:** Phân tích độ phức tạp O(1) và O(N), thao tác trên `std::vector`, số học đồng dư (Modular arithmetic), và xử lý trường hợp biên (Edge-case handling).

### Thành viên 2: Trần Trương Trung Hiếu – MSSV: 25110021
* **Ví dụ tự chạy tay (5-8 phần tử):**
  * Chọn bộ tham số `a = 5, c = 1, m = 8`, hạt giống `X0 = 2`, sinh N = 7 phần tử theo công thức `X[n+1] = (3 * X[n] + 1) mod 8`:
    1. `X1 = (5 * 2 + 1) mod 8 = 11 mod 8 = 3`
    2. `X2 = (5 * 3 + 1) mod 8 = 16 mod 8 = 0`
    3. `X3 = (5 * 0 + 1) mod 8 = 1 mod 8 = 1`
    4. `X4 = (5 * 1 + 1) mod 8 = 6 mod 8 = 6`
    5. `X5 = (5 * 6 + 1) mod 8 = 31 mod 8 = 7`
    6. `X6 = (5 * 7 + 1) mod 8 = 36 mod 8 = 4`
    7. `X7 = (5 * 4 + 1) mod 8 = 21 mod 8 = 5` 
    Kiểm tra chu kỳ (Period):
    Tiếp tục tính thêm 1 bước: `X8 = (5 * 5 + 1) mod 8 = 26 mod 8 = 2` (quay lại đúng hạt giống ban đầu, chu kỳ = 8)
  * **Kiểm tra cặp liên tiếp (Serial Pairs):** Các cặp số thu được là `(3,0), (0,1), (1,6), (6,7), (7,4), (4,5)`. Các cặp số không trùng lặp nhau trong 1 chu kỳ.
* **Giải thích sự phù hợp của thuật toán và cấu trúc dữ liệu:** Thuật toán LCG sử dụng phép toán số học đồng dư (Modular Arithmetic) để tạo ra số tiếp theo dựa trên giá trị hiện tại. Sử dụng `std::vetor<double>` để lưu trữ chuỗi số, giúp truy xuất từng phần tử và các cặp liên tiếp thông qua chỉ số với độ phức tạp O(1). Sử dụng kiểu `uint64_t` cho các phép tính trung gian nhằm hạn chế hiện tượng tràn số khi thực hiện phép nhân và phép cộng trong LCG.
* **Các chủ đề trong đề cương DSA cần dùng cho phần việc cá nhân:** Mảng động (std::vector) và thao tác truy xuất phần tử, phân tích độ phức tạp O(1) và O(N), số học đồng dư (Modular Arithmetic), xử lý các trường hợp biên (Edge-case Handling).