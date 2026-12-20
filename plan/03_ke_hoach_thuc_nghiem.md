# Kế hoạch Thực nghiệm & Đánh giá (Phục vụ Phần III Báo cáo)

Yêu cầu của giảng viên cho Phần III:
> *"Đánh giá cấu trúc dữ liệu và thuật toán thông qua việc chạy chương trình với nhiều bộ dữ liệu có kích thước khác nhau và thực hiện nhiều lần chạy trên một bộ dữ liệu; so sánh kết quả chạy thực nghiệm với những phân tích lý thuyết."*

Tài liệu này thiết kế một **quy trình thực nghiệm khoa học, tái lập được (reproducible)** và có giá trị phân tích cao ở bậc Thạc sĩ.

---

## 1. Môi trường & Quy trình Đo đạc Chuẩn hóa

- **Ghi nhận cấu hình máy đo (bắt buộc đưa vào báo cáo):** Model CPU, số nhân/luồng, xung nhịp, dung lượng RAM, Hệ điều hành, phiên bản Python/C++ compiler.
- **Quy trình đo thời gian chính xác:**
  - Tắt các ứng dụng nặng nền khi chạy benchmark chính thức.
  - Thực hiện **2–3 lần chạy làm nóng (warm-up runs)** không tính vào kết quả để ổn định bộ nhớ đệm/trình thông dịch.
  - Với mỗi bộ dữ liệu $(N, \text{density}, \text{formation})$, chạy lặp lại **$R = 15$ đến $30$ lần** (với $N$ rất lớn chạy $R = 10$ lần) bằng bộ đếm độ phân giải nano-giây (`time.perf_counter_ns()` trong Python hoặc `std::chrono::steady_clock` trong C++).
  - Ghi nhận **chỉ thời gian thuật toán MST** (tách biệt với thời gian sinh dữ liệu và dựng đồ thị KD-Tree để so sánh chính xác với công thức lý thuyết $O((|V|+|E|)\lg|V|)$!).
  - Đo bộ nhớ đỉnh (Peak Memory) bằng `tracemalloc` (Python) hoặc bộ đếm cấp phát nút (C++).
  - **Cố định `random_seed`** cho mọi bộ dữ liệu và lưu lại file dữ liệu vào `data/` để đảm bảo 100% có thể chạy lại ra đúng kết quả khi giảng viên yêu cầu kiểm chứng.
- **Thống kê báo cáo trên mỗi cấu hình:**
  - Thời gian trung bình ($\mu$), Độ lệch chuẩn ($\sigma$), Trung vị (Median), Nhỏ nhất (Min), Lớn nhất (Max), và Hệ số biến thiên ($\text{CV} = \sigma/\mu$).

---

## 2. Ma trận Bộ dữ liệu Thực nghiệm (4 Nhóm Thí nghiệm)

### Thí nghiệm 1 (Trọng tâm): Đánh giá khả năng mở rộng trên Đàn Drone 3D Thưa ($|E| = O(|V|)$)
- **Mục tiêu:** Đánh giá bài toán thực tế của Drone Show (tầm phát sóng giới hạn $R_{\max}$, bậc trung bình $k \approx 12\text{–}18$ láng giềng/drone) và kiểm chứng độ phức tạp lý thuyết **$O(|V|\lg|V|)$**.
- **Kích thước $N$ (số drone):** `100, 250, 500, 1000, 2000, 3500, 5000, 7500, 10000`.
- **Đội hình khảo sát:** Sphere 3D, Double Helix, Random 3D Swarm.
- **Thuật toán chạy:**
  - `Prim + Binomial Heap` (chính)
  - `Prim + Min-Cached Binomial Heap` (cải tiến)
  - `Prim + Indexed Binary Heap` (đối chứng 1)
  - `Prim + Fibonacci Heap` (đối chứng 2)
- **Số lần lặp:** $R = 20$ lần / kích thước (cho $N \le 5000$), $R = 10$ lần (cho $N > 5000$).

### Thí nghiệm 2: Đánh giá theo Mật độ Đồ thị — Thưa vs Trung bình vs Dày ($|E| = O(|V|^2)$)
- **Mục tiêu:** Kiểm chứng chính xác Slide 4 của giảng viên:
  - Đồ thị thưa ($|E| = O(|V|)$): cả 3 phiên bản đều $O(|V|\lg|V|)$.
  - Đồ thị dày ($|E| = O(|V|^2)$): Binary Heap & Binomial Heap là **$O(|V|^2\lg|V|)$**, còn Fibonacci Heap là **$O(|V|^2)$** (nhờ `DECREASE-KEY` khấu hao $O(1)$!).
- **Kích thước $N$:** `100, 200, 400, 600, 800, 1000, 1500` (với mật độ 10%, 30%, 50%, 80%).
- **Số lần lặp:** $R = 15$ lần / cấu hình.
- **Kỳ vọng khoa học:** Khi số lần `DECREASE-KEY` tăng mạnh theo $|E|$, biểu đồ sẽ cho thấy độ dốc của Binomial Heap khớp đường $|E|\lg|V|$, và thấy điểm cắt (nếu đủ lớn) với Fibonacci Heap.

### Thí nghiệm 3 (Bản chất Binomial Heap): Thử nghiệm Hợp nhất Cụm Drone — Sức mạnh thao tác `UNION`
- **Mục tiêu:** Chứng minh trực tiếp ưu thế cốt lõi trên Slide 2 (`UNION`: Binomial Heap **$O(\lg n)$** vs Binary Heap **$\Theta(n)$**).
- **Kịch bản A (Micro-benchmark `UNION`):** Hợp nhất liên tiếp $K$ cụm drone (mỗi cụm kích thước $m$, tổng $N = K \cdot m$ từ $1.000$ đến $50.000$ phần tử) thành 1 heap duy nhất.
- **Kịch bản B (`MST-Mergeable-Heap` từ Slide 38):** Chạy thuật toán hợp nhất thành phần dùng `Binomial-Heap-Union` so với `Binary-Heap-Union` trên đàn drone $N = 200, 500, 1000, 2000, 3000$.
- **Kỳ vọng khoa học:** Đồ thị thời gian của Binary Heap tăng theo đường cong bậc hai/tuyến tính mạnh khi `UNION`, trong khi Binomial Heap gần như phẳng (logarithmic), nhanh hơn hàng chục đến hàng trăm lần ở $N$ lớn!

### Thí nghiệm 4: Kiểm chứng Đặc tính Nội tại của Binomial Heap & Khôi phục Sự cố Động
- **4A – Kiểm chứng lý thuyết cấu trúc Binomial Heap:**
  - Ghi lại số lượng cây tối đa trong root-list qua các kích thước $N \in [100, 10000]$ và đối chiếu với cận trên lý thuyết $\lfloor \lg N \rfloor + 1$ (Slide 14).
  - Đo số phép `BINOMIAL-LINK` trung bình trên mỗi lệnh `INSERT` trong pha khởi tạo $N$ drone $\Rightarrow$ kiểm chứng giá trị hội tụ $\approx 1$ (xác nhận chi phí khấu hao $O(1)$ của `INSERT`!).
  - Đo phân bố số bước nổi (`key swaps`) trung bình trên mỗi lệnh `DECREASE-KEY` so với cận trên chiều cao $\lfloor \lg N \rfloor$ (Slide 33).
- **4B – Đánh giá Khôi phục động khi Drone hỏng (Phần IV):**
  - Với đàn $N = 2.000$ và $5.000$ drone, giả lập hỏng $1\%, 2\%, 5\%$ drone $\to$ so sánh thời gian **Khôi phục cục bộ** vs **Chạy lại Prim toàn phần**, cùng mức chênh lệch chất lượng tổng trọng số $W(T)$.

---

## 3. Phương pháp So sánh Thực nghiệm vs Phân tích Lý thuyết

Đây là phần giảng viên rất chú trọng ở bậc Thạc sĩ. Không chỉ vẽ đồ thị thời gian chạy $T(N)$ rồi nhận xét cảm tính, chúng ta áp dụng **3 kỹ thuật định lượng**:

1. **Biểu đồ tỉ số chuẩn hóa (Normalized Ratio Plot):**
   - Đặt hàm lý thuyết $f(V, E) = (|V| + |E|)\lg_2|V|$.
   - Tính tỉ số thực nghiệm:
     $$c(N) = \frac{T_{\text{thực nghiệm}}(N)}{(|V| + |E|)\lg_2|V|}$$
   - **Ý nghĩa:** Nếu $c(N)$ dao động quanh một **hằng số dương ổn định** khi $N$ tăng từ $500 \to 10.000$, ta đã chứng minh chặt chẽ bằng thực nghiệm rằng độ phức tạp thực tế tuân theo đúng $\Theta((|V|+|E|)\lg|V|)$.
2. **Hồi quy tuyến tính theo biến lý thuyết ($R^2$ Fit):**
   - Khớp mô hình $T(N) = a \cdot f(V, E) + b$ trên tập điểm thực nghiệm, báo cáo hệ số xác định **$R^2$** (kỳ vọng $R^2 > 0.98$) và phần dư (residuals).
3. **Đếm số thao tác cơ sở độc lập phần cứng (Operation Counting):**
   - Đếm chính xác số lần gọi `EXTRACT-MIN` ($= |V|$), số lần `DECREASE-KEY` ($\le |E|$), số phép so sánh khóa và số lần `BINOMIAL-LINK`.
   - Giải thích rõ tại sao cùng bậc $O((|V|+|E|)\lg|V|)$ nhưng **hằng số $c_{\text{Binomial}} > c_{\text{Binary}}$** trong Prim thuần:
     - Binary Heap lưu trên mảng liên tục $\Rightarrow$ tận dụng tốt **CPU L1/L2 Cache** (spatial locality), không tốn chi phí cấp phát nút rời rạc.
     - Binomial Heap dùng cấu trúc con trỏ động LCRS (4 con trỏ/nút) $\Rightarrow$ xảy ra *pointer chasing* (cache miss cao hơn), đổi lại đạt sức mạnh tuyệt đối **$O(\lg n)$ khi hợp nhất (`UNION`)** mà Binary Heap không thể làm được ($\Theta(n)$).
   - *(Cách phân tích trung thực, sâu sắc như vậy được hội đồng Thạc sĩ đánh giá rất cao hơn nhiều so với việc cố "làm đẹp" số liệu!)*

---

## 4. Danh sách Biểu đồ & Bảng cần xuất cho Báo cáo in (`results/`)

Tất cả biểu đồ xuất định dạng **PNG 300 DPI** (và SVG/PDF nếu dùng LaTeX), font chữ tiếng Việt rõ ràng, có thanh sai số (error bars $\pm \sigma$):

1. **Bảng 3.1:** Bảng số liệu chi tiết Thí nghiệm 1 ($N = 100 \dots 10.000$): $|V|, |E|$, Mean ± Std thời gian (ms) của 4 biến thể Heap, Peak RAM (MB).
2. **Hình 3.1:** Đồ thị thời gian chạy $T(N)$ của `Prim + Binomial Heap` vs `Binary Heap` vs `Fibonacci Heap` trên đàn drone 3D thưa ($N = 100 \dots 10.000$, có error bars).
3. **Hình 3.2:** Biểu đồ kiểm chứng lý thuyết — (a) So sánh đường thực nghiệm và đường khớp $a \cdot (|V|+|E|)\lg|V| + b$ ($R^2$); (b) Biểu đồ tỉ số chuẩn hóa $c(N) = T(N) / ((|V|+|E|)\lg|V|)$.
4. **Hình 3.3:** Đồ thị ảnh hưởng của mật độ cạnh ($|E|/|V|$ từ thưa đến dày): so sánh `Binomial Heap` vs `Binary Heap` vs `Fibonacci Heap` (đối chứng Slide 4).
5. **Hình 3.4:** Biểu đồ **Sức mạnh thao tác `UNION`**: Thời gian hợp nhất cụm drone & chạy `MST-Mergeable-Heap` giữa `Binomial Heap` ($O(\lg n)$) và `Binary Heap` ($\Theta(n)$) — *biểu đồ đinh của báo cáo!*
6. **Hình 3.5:** Biểu đồ kiểm chứng đặc tính nội tại Binomial Heap: số cây gốc tối đa vs $\lfloor \lg N \rfloor + 1$, và số phép `BINOMIAL-LINK` trung bình/lần chèn.
7. **Hình 3.6:** So sánh chi phí bộ nhớ (RAM) và chất lượng cây khung (tổng năng lượng RF, chiều sâu hop) giữa hàm trọng số Euclid thuần và hàm trọng số Energy-Battery Aware.
