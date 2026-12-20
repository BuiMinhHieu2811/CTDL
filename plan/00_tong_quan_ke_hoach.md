# Kế hoạch tổng thể Bài tập lớn: Ứng dụng Binomial Heap tìm Cây khung nhỏ nhất (MST) cho Đàn Drone (Drone Swarm)

- **Môn học:** Cấu trúc dữ liệu và Thuật toán nâng cao (Bậc Thạc sĩ)
- **Tài liệu gốc bám sát:** `Slides/Lecture 9-BinomHeaps.ppt` (39 trang) và `Slides/Lecture 11-Binary, BinomHeaps-Prim-Dijkstra.ppt`
- **Bài toán đã chốt với giảng viên:** Ứng dụng **Binomial Heap (Đống nhị thức)** giải bài toán tìm **Cây khung nhỏ nhất (Minimum Spanning Tree – MST)** cho một **đàn drone (drone swarm)** quy mô hàng nghìn drone trong một buổi trình diễn ánh sáng (drone light show), xuất phát từ **1 drone gốc (root/leader drone)** để bao trùm toàn bộ đàn.
- **Sản phẩm cần mang vào buổi thi kết thúc môn:**
  1. **Báo cáo đã in** (đủ 4 phần: I. Bài toán, II. Giải pháp, III. Chương trình và đánh giá, IV. Tính sáng tạo).
  2. **Máy tính & Chương trình ứng dụng** (chạy demo trực tiếp, trực quan hóa 3D đàn drone, minh họa Binomial Heap và chạy thực nghiệm so sánh).

---

## 1. Phân tích cốt lõi từ Slide bài giảng (`Lecture 9-BinomHeaps.ppt`)

Để bài tập lớn đạt chuẩn Thạc sĩ và bám sát ý đồ học thuật của giảng viên, kế hoạch khai thác **cả hai mạch thuật toán** xuất hiện trong Slide 9:

| Khía cạnh trong Slide 9 | Nội dung chính | Cách tích hợp vào bài tập lớn Drone Swarm |
|---|---|---|
| **Định nghĩa & Tính chất** (Slides 6–17) | Cây nhị thức $B_k$ ($2^k$ nút, cao $k$, $\binom{k}{i}$ nút ở độ sâu $i$), biểu diễn *Left-Child Right-Sibling* (`p`, `child`, `sibling`, `degree`, `key`, `head[H]`). | Cài đặt chuẩn con trỏ/tham chiếu LCRS đúng như slide; kiểm chứng bất biến tự động sau mỗi thao tác. |
| **Các thao tác cơ bản** (Slides 18–35) | `MAKE-HEAP` $\Theta(1)$, `MINIMUM` $O(\lg n)$, `LINK` $O(1)$, `MERGE`/`UNION` $O(\lg n)$, `INSERT` $O(\lg n)$ worst-case, `EXTRACT-MIN` $\Theta(\lg n)$, `DECREASE-KEY` $\Theta(\lg n)$, `DELETE` $O(\lg n)$. | Cài đặt đầy đủ 100% thao tác; bổ sung **bảng ánh xạ vị trí nút `node_ptr[v]`** để khắc phục việc Binomial Heap không hỗ trợ `SEARCH` hiệu quả (Slide 5 & Slide 33 dòng 8). |
| **Thuật toán chính: Prim + Binomial Heap** (Slides 3–4, 36, 39) | `MST-PRIM(G, w, r)` xuất phát từ **1 đỉnh gốc $r$**, độ phức tạp $O((|V|+|E|)\lg|V|)$. Đồ thị thưa ($|E|=O(|V|)$): $O(|V|\lg|V|)$; đồ thị dày: $O(|V|^2\lg|V|)$. | **Trọng tâm chính (đúng đề tài đã chốt):** Xuất phát từ 1 **drone gốc (Root/Master Drone)** lan truyền kết nối tạo cây khung nhỏ nhất phủ toàn bộ $N$ drone ($N = 100 \to 10.000$). |
| **Thuật toán mở rộng: `MST-MERGEABLE-HEAP`** (Slides 37–38) | Dùng mảng các đống nhị thức cạnh `BinomialEdge* E[N]` và hợp nhất hai thành phần bằng **`BINOMIAL-HEAP-UNION(Ei, Ej)`** ($O(\lg n)$ so với $\Theta(n)$ của Binary Heap). | **Điểm nhấn sáng tạo (Phần IV) & Đối chứng thực nghiệm:** Mô phỏng bài toán **Hợp nhất nhiều cụm/tiểu đội drone** (multi-cluster takeoff/formation merge) để chứng minh **ưu thế tuyệt đối $O(\lg n)$ của thao tác `UNION`** trên Binomial Heap so với Binary Heap! |

---

## 2. Cấu trúc thư mục kế hoạch (`plan/`)

Bộ kế hoạch được chia thành 5 tài liệu chi tiết:

1. [`00_tong_quan_ke_hoach.md`](./00_tong_quan_ke_hoach.md) — Lộ trình tổng thể, các giai đoạn, mốc kiểm soát và phân công nhóm.
2. [`01_de_cuong_bao_cao.md`](./01_de_cuong_bao_cao.md) — Đề cương chi tiết từng tiểu mục cho 4 phần báo cáo in (I, II, III, IV) kèm ví dụ tính tay.
3. [`02_thiet_ke_chuong_trinh.md`](./02_thiet_ke_chuong_trinh.md) — Kiến trúc phần mềm, lựa chọn công nghệ, cấu trúc dữ liệu chi tiết, thuật toán và giao diện demo 3D.
4. [`03_ke_hoach_thuc_nghiem.md`](./03_ke_hoach_thuc_nghiem.md) — Thiết kế bộ dữ liệu, kịch bản benchmark đa kích thước/lặp nhiều lần và phương pháp đối chứng thực nghiệm vs lý thuyết.
5. [`04_tinh_sang_tao_va_bao_ve.md`](./04_tinh_sang_tao_va_bao_ve.md) — Thiết kế chi tiết các điểm sáng tạo bậc Thạc sĩ (Phần IV) và bộ câu hỏi phản biện dự kiến khi thi vấn đáp.

---

## 3. Lộ trình thực hiện chi tiết (6 Giai đoạn)

### Giai đoạn 1: Chốt mô hình bài toán & Đặc tả toán học (Ngày 1–2)
- [ ] Chốt mô hình đồ thị cho đàn drone 3D:
  - Đỉnh $V$: $N$ drone với tọa độ 3D $(x_i, y_i, z_i)$, mức pin $b_i \in (0, 1]$, vai trò (1 drone gốc $r$ và $N-1$ drone thường).
  - Cạnh $E$: Hai drone $u, v$ có thể liên lạc nếu khoảng cách Euclid $d(u,v) \le R_{\max}$ (tầm phát sóng vô tuyến — *3D Unit Disk Graph* / hoặc $k$-NN đảm bảo liên thông).
  - Hàm trọng số $w(u,v)$: Mô hình tiêu thụ năng lượng truyền thông RF thực tế (tỉ lệ theo $d(u,v)^\gamma$ + hệ số suy hao/pin), đồng thời giữ chế độ trọng số cơ bản $w(u,v)=d(u,v)$ để dễ kiểm chứng.
- [ ] Thiết kế **1 ví dụ nhỏ bằng tay** ($N = 6$ hoặc $7$ drone) chạy từng bước Prim + Binomial Heap, vẽ trạng thái danh sách gốc $B_0, B_1, B_2$ sau từng lần `EXTRACT-MIN` và `DECREASE-KEY`.
- [ ] Chốt ngôn ngữ lập trình & kiến trúc ứng dụng (xem `02_thiet_ke_chuong_trinh.md`).

### Giai đoạn 2: Cài đặt lõi Cấu trúc dữ liệu & Thuật toán (Ngày 3–6)
- [ ] Cài đặt **Binomial Heap** chuẩn theo Slide 9 (LCRS):
  - `make_heap`, `minimum`, `link`, `merge`, `union`, `insert`, `extract_min`, `decrease_key`, `delete`.
  - Bảng ánh xạ con trỏ `handle[v]` cho `decrease_key` và `delete` trong $O(\lg n)$ (lưu ý cập nhật `handle` khi đổi chỗ khóa & dữ liệu phụ!).
  - Bộ đếm instrumentation (đếm số lần `link`, `union`, `extract_min`, `decrease_key`, độ dài lớn nhất của root-list).
- [ ] Cài đặt các cấu trúc đối chứng (baselines):
  - **Binary Heap** (Indexed Min-Heap hỗ trợ `decrease_key` trong $O(\lg n)$ và `union` trong $\Theta(n)$).
  - **Fibonacci Heap** (đối chứng lý thuyết theo bảng Slide 2, 4, 39).
  - **Disjoint Set Union (DSU / Union-Find)** phục vụ `MST-MERGEABLE-HEAP`.
- [ ] Cài đặt các thuật toán MST:
  - `Prim + Binomial Heap` (chính).
  - `Prim + Binary Heap` (đối chứng 1).
  - `Prim + Fibonacci Heap` (đối chứng 2).
  - `MST-Mergeable-Heap` (Slide 38) với Binomial Heap vs Binary Heap (đối chứng ưu thế `UNION`).
- [ ] Viết **Unit Tests & Invariant Checker**:
  - Kiểm tra mọi tính chất của Binomial Heap sau mỗi phép toán (heap-ordered, bậc duy nhất, kích thước $2^k$, số cây $\le \lfloor\lg n\rfloor + 1$).
  - Kiểm tra tổng trọng số MST của tất cả các thuật toán phải **khớp nhau tuyệt đối** (sai số $< 10^{-9}$) trên 100+ đồ thị ngẫu nhiên và đồ thị drone 3D.

### Giai đoạn 3: Xây dựng Bộ sinh dữ liệu Drone Show & Tính năng sáng tạo (Ngày 7–9)
- [ ] Xây dựng bộ sinh đội hình 3D Drone Show thực tế (hỗ trợ $N$ từ 10 đến 10.000+ drone):
  - Đội hình hình cầu (3D Sphere), xoắn ốc (Double Helix), hình sao/chữ/logo 3D, lưới lập phương (3D Grid), đa cụm cất cánh (Multi-Cluster Swarm), và phân bố ngẫu nhiên có kiểm soát tính liên thông.
- [ ] Tối ưu hóa việc dựng đồ thị lân cận 3D bằng **KD-Tree / Spatial Grid Hash** (tránh nút thắt $O(N^2)$ khi $N = 10.000$, giúp dựng đồ thị thưa chỉ mất vài mili-giây).
- [ ] Cài đặt các mô-đun **Tính sáng tạo (Phần IV)**:
  1. Hàm trọng số năng lượng RF + nhận thức pin (*Energy & Battery-Aware Weighting*).
  2. Chế độ **Hợp nhất nhiều tiểu đội drone** (*Multi-Cluster Swarm Merge*) dùng `BINOMIAL-HEAP-UNION`.
  3. Chế độ **Chịu lỗi động** (*Dynamic Drone Failure / Backup Drone Join*) dùng `DELETE` / `INSERT` / `DECREASE-KEY` và tái kết nối cục bộ.
  4. Phiên bản tối ưu **Min-Cached Binomial Heap** (lưu con trỏ `min_node` giảm `MINIMUM` xuống $O(1)$) để so sánh hiệu năng.

### Giai đoạn 4: Xây dựng Ứng dụng Demo Trực quan 3D (Ngày 10–12)
- [ ] Xây dựng giao diện ứng dụng chạy trên laptop khi bảo vệ:
  - **Tab 1 – Drone Show 3D MST Simulator:** Chọn đội hình, số lượng drone ($N$), tầm phủ sóng $R$, vị trí drone gốc $r$; hiển thị cây khung 3D xoay/zoom mượt mà, tô màu theo độ sâu (hop count từ drone gốc) và năng lượng liên kết.
  - **Tab 2 – Step-by-Step Binomial Heap Inspector:** Chạy từng bước thuật toán Prim trên đàn nhỏ ($N=8\text{–}20$), hiển thị song song đồ thị 3D đang mở rộng và **rừng cây nhị thức $B_0, B_1, B_2, \dots$** biến đổi trực tiếp sau mỗi thao tác.
  - **Tab 3 – Multi-Cluster Merge & Fault Recovery Demo:** Demo hợp nhất 2–4 cụm drone bằng `UNION` và mô phỏng một số drone bị sự cố giữa show rồi hệ thống tự khôi phục cây khung.
  - **Tab 4 – Benchmark & Theory Comparison:** Chạy thực nghiệm, hiển thị biểu đồ thời gian thực và xuất file CSV/PNG chất lượng cao cho báo cáo in.

### Giai đoạn 5: Chạy Thực nghiệm, Thu thập Số liệu & Phân tích (Ngày 13–15)
- [ ] Chạy toàn bộ ma trận thực nghiệm (nhiều kích thước $N \in \{100, 500, 1000, 2000, 5000, 10000\}$, nhiều mật độ cạnh: thưa/trung bình/dày, lặp $10\text{–}30$ lần/bộ dữ liệu).
- [ ] Tính thống kê: Trung bình (Mean), Độ lệch chuẩn (Std), Min/Max, bộ nhớ RAM đỉnh, số thao tác cơ sở.
- [ ] Kiểm chứng khớp lý thuyết:
  - Vẽ đồ thị $T(N)$ vs đường lý thuyết $c \cdot (|V|+|E|)\lg|V|$.
  - Vẽ tỉ số chuẩn hóa $T(N) / ((|V|+|E|)\lg|V|)$ để chứng minh tiệm cận hằng số $c$.
  - Giải thích sâu sắc sự chênh lệch hằng số thực tế (cache locality của mảng Binary Heap vs pointer-chasing của Binomial Heap trong Prim thuần, và sự vượt trội áp đảo của Binomial Heap trong bài toán `UNION`).
- [ ] Xuất toàn bộ biểu đồ độ phân giải cao (300 DPI) và bảng LaTeX/Word.

### Giai đoạn 6: Viết Báo cáo in, Rà soát & Tập dượt Bảo vệ (Ngày 16–19)
- [ ] Soạn thảo đầy đủ báo cáo theo đúng cấu trúc 4 phần của giảng viên (dùng Word hoặc LaTeX chuẩn học thuật, trích dẫn CLRS & Vuillemin 1978).
- [ ] Chèn đầy đủ hình vẽ cây nhị thức, ví dụ chạy tay, sơ đồ kiến trúc, bảng số liệu và biểu đồ thực nghiệm.
- [ ] Kiểm tra chéo báo cáo với mã nguồn (đảm bảo pseudocode, tên hàm, số liệu thống nhất 100%).
- [ ] In báo cáo, đóng gáy đẹp; kiểm tra chạy ứng dụng offline 100% trên laptop mang đi thi (không phụ thuộc mạng Internet).
- [ ] Tập dượt thuyết trình 10–15 phút và luyện trả lời bộ câu hỏi phản biện trong `04_tinh_sang_tao_va_bao_ve.md`.

---

## 4. Gợi ý phân công công việc trong nhóm (cho nhóm 3–4 học viên)

| Vai trò | Trách nhiệm chính |
|---|---|
| **Thành viên 1 (Core Algorithms & Theory)** | Cài đặt chuẩn `BinomialHeap`, `BinaryHeap`, `FibonacciHeap`, `Prim`, `MST-Mergeable-Heap`, viết Unit Test & Invariant Checker; viết **Phần II (Giải pháp & Chứng minh lý thuyết)**. |
| **Thành viên 2 (Drone Modeling & Creativity)** | Thiết kế mô hình bài toán 3D Drone Swarm, bộ sinh đội hình 3D, KD-Tree, hàm trọng số năng lượng RF, mô-đun Multi-Cluster Merge & Fault Recovery; viết **Phần I (Bài toán)** và **Phần IV (Tính sáng tạo)**. |
| **Thành viên 3 (Benchmarking & Visualization)** | Thiết kế & chạy bộ thực nghiệm đa kích thước, phân tích thống kê so sánh lý thuyết–thực nghiệm, vẽ biểu đồ 300 DPI, xây dựng giao diện Demo 3D; viết **Phần III (Chương trình và đánh giá)**. |
| **Cả nhóm (Review & Defense)** | Đọc chéo thống nhất thuật ngữ, hiệu đính báo cáo in, kiểm thử demo offline và luyện hỏi đáp phản biện. |

---

## 5. Cấu trúc thư mục dự án đề xuất trong `D:\ctdl\`

```text
D:\ctdl\
├── Slides\                         # Tài liệu bài giảng gốc
├── plan\                           # Bộ tài liệu kế hoạch (hiện tại)
├── src\                            # Mã nguồn chương trình
│   ├── core\                       # BinomialHeap, BinaryHeap, FibonacciHeap, DSU
│   ├── graph\                      # DroneSwarmGraph, 3D formations, RF cost model, SpatialIndex
│   ├── algorithms\                 # Prim (3 variants), MST-Mergeable-Heap, Dynamic Repair
│   ├── benchmark\                  # Script chạy thực nghiệm đa kích thước, xuất CSV & biểu đồ
│   └── app\                        # Ứng dụng giao diện 3D Demo (Streamlit/Plotly hoặc Desktop)
├── tests\                          # Unit tests & Binomial Heap invariant verification
├── data\                           # Các bộ dữ liệu đàn drone lưu cố định (tái lập được kết quả)
├── results\                        # Bảng CSV, ảnh biểu đồ 300 DPI cho báo cáo
└── report\                         # File nguồn báo cáo (LaTeX/Word) và bản PDF sẵn sàng in
```
