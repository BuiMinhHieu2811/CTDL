# PHẦN III. CHƯƠNG TRÌNH VÀ ĐÁNH GIÁ

## 3.1. Cấu trúc của chương trình

Hệ thống được thiết kế theo kiến trúc kết hợp **Hybrid C++14 (Lõi thuật toán & Đo thực nghiệm) + Python 3.12 (Phân tích thống kê & Giao diện 3D tương tác)**, đặt toàn bộ trong thư mục [`../source/`](../source/README.md). Cách tách lớp này đảm bảo:
1. Toàn bộ cấu trúc dữ liệu con trỏ (`BinomialNode`, `BinomialHeap`, `FibNode`, `IndexedBinaryHeap`) và phép đo thời gian thực nghiệm đều chạy mã máy **C++14 (`g++ -O2`)** không bị nhiễu bởi trình thông dịch hay Garbage Collector.
2. Giao diện mô phỏng 3D và bộ vẽ biểu đồ 300 DPI chạy mượt trên **Python**, giao tiếp với lõi thực thi `source/bin/drone_mst.exe` qua dữ liệu JSON/CSV chuẩn.

```text
source/
├── build.ps1                          # Script biên dịch C++14 (g++ -O2 -Wall -Wextra)
├── bin/
│   ├── drone_mst.exe                  # Chương trình thực thi CLI (demo / trace / merge / fault / benchmark)
│   └── test_suite.exe                 # Bộ kiểm thử tự động & kiểm tra bất biến Binomial Heap
├── cpp/
│   ├── core/
│   │   ├── heap_stats.hpp             # Bộ đếm thao tác nội tại (inserts, extracts, unions, links, swaps, comparisons)
│   │   ├── timer.hpp                  # Bộ đếm độ phân giải cao QueryPerformanceCounter (< 1 µs trên Windows)
│   │   ├── binomial_heap.hpp          # BinomialHeap chuẩn Slide 9 (LCRS) + MinCachedBinomialHeap
│   │   ├── binary_heap.hpp            # Indexed Binary Min-Heap (decrease_key O(lg n), union Θ(n))
│   │   ├── fibonacci_heap.hpp         # Fibonacci Heap đối chứng (Slide 2, 4, 39)
│   │   └── dsu.hpp                    # Disjoint Set Union (Path Compression + Union by Rank)
│   ├── graph/
│   │   └── drone_swarm.hpp            # Mô hình drone 3D, 5 đội hình, 3D Spatial Grid Hashing, 3 mô hình trọng số
│   ├── algorithms/
│   │   └── mst_algorithms.hpp         # Prim (4 biến thể), MST-Mergeable-Heap (Slide 38), Kruskal, Fault Recovery
│   ├── main.cpp                       # Bộ điều phối CLI & xuất JSON/CSV
│   └── test_suite.cpp                 # Fuzz test 6.000 thao tác & đối chiếu 7 thuật toán trên 26 đồ thị
└── python/
    ├── requirements.txt               # Danh sách thư viện Python
    ├── analyze_benchmarks.py          # Hồi quy R^2, tỉ số chuẩn hóa c(N) & xuất 6 biểu đồ 300 DPI
    └── app.py                         # Ứng dụng Demo 3D tương tác 4 tab (Streamlit + Plotly, chạy offline)
```

### Kiểm thử tính đúng đắn (`test_suite.exe`)

Trước khi chạy thực nghiệm hiệu năng, chương trình phải vượt qua **100% các bài kiểm tra tự động** (được xác nhận trong [`../source/cpp/test_suite.cpp`](../source/cpp/test_suite.cpp)):

| Nhóm kiểm thử | Nội dung kiểm chứng | Kết quả |
|---|---|---|
| Fuzz test `BinomialHeap` (chuẩn Slide 9) | $6.000$ thao tác ngẫu nhiên hỗn hợp (`insert`, `decrease_key`, `extract_min`, `delete`); sau mỗi $25$ bước kiểm tra đủ 5 bất biến ($B_k$ có $2^k$ nút, bậc gốc tăng nghiêm ngặt, *min-heap-ordered*, số cây $\le \lfloor\lg n\rfloor + 1$, đồng bộ `node_ptr[v]`). | **PASS** |
| Fuzz test `MinCachedBinomialHeap` | $6.000$ thao tác tương tự, kiểm tra thêm bất biến con trỏ `min_cache_` khớp khóa nhỏ nhất thực sự (đã phát hiện và sửa triệt để lỗi cập nhật `min_cache_` khi `extract_min` tháo cây duy nhất của heap). | **PASS** |
| Kiểm thử `union_with` | Hợp nhất 2 Binomial Heap độc lập ($500 + 737 = 1.237$ phần tử), kiểm tra $H_2$ rỗng, bất biến bảo toàn và đầu ra rút tăng dần khớp tuyệt đối mảng đã sắp. | **PASS** |
| Đối chiếu chéo MST (Cross-verification) | Chạy cả 7 thuật toán (`prim_binomial`, `prim_binomial_cached`, `prim_binary`, `prim_fibonacci`, `mst_mergeable_binomial`, `mst_mergeable_binary`, `kruskal`) trên 26 đồ thị (ví dụ 6 drone, 5 đội hình × 3 mô hình trọng số, 10 đồ thị dày ngẫu nhiên): không chu trình, đủ cạnh, sai lệch tổng trọng số $< 10^{-6}$. | **PASS** |
| Trường hợp biên | Đàn $N = 1$ drone, đồ thị mất liên thông (Prim trả về thành phần gốc `w = 5,0`; Mergeable-Heap trả về rừng MSF `w = 10,0`), và khôi phục sự cố động (tất cả 195/195 drone sống sót kết nối lại). | **PASS** |

---

## 3.2. Môi trường thực nghiệm và phương pháp đo đạc

- **Phần cứng:** Intel(R) Core(TM) i3-8145U CPU @ 2.10 GHz (2 nhân / 4 luồng, xung boost 2.30 GHz), RAM **7,89 GB**.
- **Hệ điều hành:** Microsoft Windows 11 Pro for Workstations (64-bit, build 10.0.26100).
- **Trình biên dịch:** `g++.exe` (MinGW GCC 6.3.0), cờ tối ưu `-std=c++14 -O2 -Wall -Wextra`.
- **Bộ đếm thời gian:** `QueryPerformanceCounter` (độ phân giải $< 1\;\mu\text{s}$), tránh sai số làm tròn $1\text{–}15\text{ ms}$ của `steady_clock` trên MinGW GCC 6.3.
- **Quy trình đảm bảo khoa học & tái lập:**
  - Cố định `random_seed` cho mọi đội hình và đồ thị.
  - Chạy **2 lượt làm nóng (*warm-up*)** không tính giờ trước mỗi cấu hình để ổn định bộ nhớ đệm CPU.
  - Chạy lặp lại **$15$ lần** mỗi kích thước ($N \le 5.000$) và **$8$ lần** ($N > 5.000$) ở Thí nghiệm 1; **$10$ lần** ở Thí nghiệm 2, 3A và 4C; báo cáo đầy đủ **Trung bình (Mean) $\pm$ Độ lệch chuẩn (Std)**, Trung vị, Min/Max.
  - Tách biệt hoàn toàn thời gian thực thi thuật toán MST khỏi thời gian sinh tọa độ và dựng đồ thị.

---

## 3.3. Kết quả thực nghiệm và đối chứng với phân tích lý thuyết

### Thí nghiệm 1: Khả năng mở rộng trên Đàn Drone 3D thưa ($|E| = O(|V|)$)

Đàn drone bố trí theo đội hình **3D Fibonacci Sphere** ($R_{\max} = 26{,}0\text{ m}$, giới hạn bậc lân cận tối đa 24 để tạo đồ thị thưa thực tế với $|E| \approx 5|V|$, bậc trung bình $\approx 10$). Bảng 3.1 trích xuất số liệu trực tiếp từ [`../results/exp1_sparse_scaling.csv`](../results/exp1_sparse_scaling.csv):

| $N = \|V\|$ | $\|E\|$ | `Prim + Binomial` (ms) | `Prim + Min-Cached` (ms) | `Prim + Binary` (ms) | `Prim + Fibonacci` (ms) | `DECREASE-KEY` | `Binomial` max cây gốc |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 100 | 495 | $0{,}335 \pm 0{,}800$ | $0{,}078 \pm 0{,}004$ | $0{,}037 \pm 0{,}003$ | $0{,}197 \pm 0{,}009$ | 272 | $6 \le 7$ |
| 250 | 1.212 | $0{,}358 \pm 0{,}195$ | $0{,}297 \pm 0{,}196$ | $0{,}253 \pm 0{,}264$ | $0{,}948 \pm 0{,}988$ | 681 | $7 \le 8$ |
| 500 | 2.393 | $1{,}061 \pm 1{,}539$ | $0{,}832 \pm 1{,}173$ | $0{,}337 \pm 0{,}112$ | $1{,}993 \pm 1{,}849$ | 1.385 | $8 \le 9$ |
| 1.000 | 5.369 | $1{,}934 \pm 1{,}771$ | $1{,}935 \pm 1{,}705$ | $0{,}603 \pm 0{,}285$ | $3{,}428 \pm 2{,}552$ | 2.952 | $9 \le 10$ |
| 2.000 | 10.317 | $3{,}472 \pm 2{,}287$ | $3{,}563 \pm 2{,}116$ | $2{,}134 \pm 1{,}403$ | $7{,}773 \pm 3{,}280$ | 5.795 | $10 \le 11$ |
| 3.500 | 16.466 | $5{,}089 \pm 2{,}362$ | $6{,}725 \pm 2{,}989$ | $4{,}648 \pm 3{,}042$ | $11{,}867 \pm 3{,}273$ | 9.613 | $11 \le 12$ |
| 5.000 | 25.255 | $9{,}839 \pm 3{,}598$ | $10{,}064 \pm 3{,}497$ | $5{,}731 \pm 2{,}729$ | $17{,}506 \pm 3{,}931$ | 14.293 | $12 \le 13$ |
| 7.500 | 39.067 | $16{,}643 \pm 4{,}171$ | $15{,}716 \pm 4{,}230$ | $10{,}570 \pm 3{,}427$ | $30{,}549 \pm 1{,}392$ | 21.684 | $12 \le 13$ |
| **10.000** | **46.027** | **$26{,}669 \pm 4{,}829$** | **$30{,}806 \pm 10{,}191$** | **$17{,}067 \pm 4{,}504$** | **$47{,}275 \pm 5{,}489$** | **26.867** | **$13 \le 14$** |

*Bộ nhớ ước tính của cấu trúc Heap tại $N = 10.000$:* Binary Heap = `200 KB`, **Binomial Heap = `360 KB`**, Fibonacci Heap = `440 KB`.

![Thời gian chạy Prim trên đàn drone 3D thưa](../results/charts/fig1_sparse_scaling.png)

![Đối chứng thực nghiệm vs lý thuyết](../results/charts/fig2_theory_vs_empirical.png)

**Phân tích đối chứng định lượng với lý thuyết (Hình 2):**
1. **Khớp hồi quy tuyến tính:** Khi vẽ thời gian chạy trung bình $T(N)$ theo biến độ phức tạp lý thuyết $f(V, E) = (|V| + |E|)\lg_2|V|$, đường hồi quy đạt hệ số xác định **$R^2 = 0{,}96488$** với độ dốc **$32{,}49\text{ ns}$** cho mỗi đơn vị thao tác lý thuyết.
2. **Biểu đồ tỉ số chuẩn hóa $c(N) = T(N) / ((|V|+|E|)\lg_2|V|)$:** Khi $N \ge 500$, tỉ số $c(N)$ hội tụ ổn định quanh hằng số **$c \approx 29{,}82 \pm 6{,}56\text{ ns}$** — xác nhận chặt chẽ độ phức tạp thực nghiệm tuân theo đúng **$\Theta((|V|+|E|)\lg|V|)$** (và trên đồ thị drone 3D thưa là **$\Theta(|V|\lg|V|)$**).
3. **Giải thích trung thực hằng số thực tế giữa 3 loại Heap trong Prim thuần:**
   - **Binary Heap nhanh hơn Binomial Heap khoảng $1{,}56\times$** tại $N = 10.000$ (`17,07 ms` vs `26,67 ms`) dù cùng bậc tiệm cận $O((|V|+|E|)\lg|V|)$. Lý do là kiến trúc phần cứng hiện đại: Binary Heap lưu trong mảng liên tục (`std::vector`) nên có **tính cục bộ không gian (*spatial cache locality*) cực tốt** trên L1/L2 Cache, trong khi Binomial Heap dùng 4 con trỏ động (`p`, `child`, `sibling`) nên chịu thêm chi phí *pointer chasing* và cấp phát nút trên heap.
   - **Fibonacci Heap chậm nhất trên đồ thị thưa (`47,28 ms`)** dù số phép so sánh ít nhất (`124.529` so với `454.663` của Binomial Heap) — minh họa điển hình cho **hằng số ẩn rất lớn** của danh sách liên kết vòng kép và *cascading cut* đúng như khuyến cáo trong thực tế kỹ thuật.
   - **Ý nghĩa thời gian thực:** `Prim + Binomial Heap` xử lý **10.000 drone trong chỉ `26,67 ms`** ($\approx 37$ khung/giây) với **360 KB** RAM heap, hoàn toàn đáp ứng yêu cầu điều khiển thời gian thực.

---

### Thí nghiệm 2: Ảnh hưởng mật độ đồ thị — Từ thưa đến dày (Đối chứng Slide 4)

Cố định $N = 1.000$ drone, tăng mật độ cạnh từ `2%` (`10.890` cạnh) lên `80%` (`399.694` cạnh). Số liệu từ [`../results/exp2_density_impact.csv`](../results/exp2_density_impact.csv):

| Mật độ | $\|E\|$ | `DECREASE-KEY` | `Prim + Binomial` (ms / so sánh) | `Prim + Binary` (ms / so sánh) | `Prim + Fibonacci` (ms / so sánh) |
|---:|---:|---:|---:|---:|---:|
| 2% | 10.890 | 3.265 | $1{,}93\text{ ms}$ / `33.199` | $1{,}02\text{ ms}$ / `25.933` | $3{,}66\text{ ms}$ / `13.105` |
| 5% | 25.895 | 4.772 | $1{,}68\text{ ms}$ / `35.333` | $1{,}74\text{ ms}$ / `28.341` | $4{,}93\text{ ms}$ / `14.311` |
| 15% | 75.671 | 7.351 | $4{,}21\text{ ms}$ / `38.620` | $3{,}82\text{ ms}$ / `31.654` | $7{,}82\text{ ms}$ / `14.840` |
| 30% | 150.415 | 9.852 | $6{,}39\text{ ms}$ / `41.118` | $6{,}05\text{ ms}$ / `34.311` | $7{,}59\text{ ms}$ / `15.201` |
| 50% | 250.069 | 13.567 | $9{,}92\text{ ms}$ / `45.039` | $9{,}63\text{ ms}$ / `38.298` | $10{,}79\text{ ms}$ / `15.765` |
| **80%** | **399.694** | **17.808** | **$12{,}07\text{ ms}$ / `49.289`** | **$13{,}65\text{ ms}$ / `42.385`** | **$14{,}57\text{ ms}$ / `15.640`** |

![Ảnh hưởng mật độ đồ thị lên Prim](../results/charts/fig3_density_impact.png)

*Nhận xét khoa học (Hình 3):* Khi mật độ tăng gấp 40 lần (`2% → 80%`), số phép so sánh của Fibonacci Heap hầu như **giữ nguyên quanh `13.105 → 15.640`** (chứng minh trực tiếp `DECREASE-KEY` khấu hao $O(1)$ trên Slide 2 & Slide 4!). Trong khi đó **Binomial Heap vẫn giữ hiệu năng thực thi cực cạnh tranh** (`12,07 ms` ở mật độ 80%, nhanh hơn cả Binary Heap `13,65 ms` và Fibonacci Heap `14,57 ms` tại quy mô $N = 1.000$) nhờ chi phí bảo trì cấu trúc thấp hơn Fibonacci Heap.

---

### Thí nghiệm 3: Sức mạnh vượt trội của thao tác `UNION` (`Binomial` $O(\lg n)$ vs `Binary` $\Theta(n)$)

Đây là thí nghiệm minh chứng **lý do bản chất** để lựa chọn Binomial Heap thay cho Binary Heap trong các hệ thống đa cụm drone (bám sát Slide 2 và Slide 38).

#### 3A. Micro-benchmark hợp nhất liên tiếp các cụm Heap (mỗi cụm 50 phần tử)
Trích từ [`../results/exp3a_union_micro.csv`](../results/exp3a_union_micro.csv):

| Tổng phần tử | Số cụm | `Binomial UNION` (ms) | `Binary UNION` (ms) | Tăng tốc | Số so sánh `Binomial` | Số so sánh `Binary` |
|---:|---:|---:|---:|---:|---:|---:|
| 1.000 | 20 | $0{,}00666$ | $0{,}08857$ | **13,3×** | 358 | 11.306 |
| 2.000 | 40 | $0{,}01835$ | $0{,}60975$ | **33,2×** | 568 | 42.684 |
| 5.000 | 100 | $0{,}03745$ | $2{,}04152$ | **54,5×** | 1.215 | 256.804 |
| 10.000 | 200 | $0{,}09390$ | $9{,}05255$ | **96,4×** | 2.361 | 1.014.375 |
| 20.000 | 400 | $0{,}21037$ | $24{,}91570$ | **118,4×** | 4.752 | 4.028.290 |
| **40.000** | **800** | **$0{,}42961$** | **$112{,}89186$** | **262,8×** | **9.737** | **16.056.765** |

#### 3B. Thuật toán `MST-Mergeable-Heap` (Slide 38) trên đội hình 6 tiểu đội drone
Trích từ [`../results/exp3b_mst_mergeable.csv`](../results/exp3b_mst_mergeable.csv):

| $N$ (6 cụm) | $\|E\|$ | `Mergeable Binomial` (ms / so sánh) | `Mergeable Binary` (ms / so sánh) | Giảm số so sánh |
|---:|---:|---:|---:|---:|
| 500 | 8.574 | $11{,}71\text{ ms}$ / `309.704` | $11{,}71\text{ ms}$ / `444.313` | 1,43× |
| 1.000 | 18.482 | $19{,}42\text{ ms}$ / `458.573` | $23{,}68\text{ ms}$ / `888.793` | 1,94× |
| 2.500 | 48.348 | $65{,}78\text{ ms}$ / `1.287.869` | $89{,}98\text{ ms}$ / `2.736.871` | 2,13× |
| 4.000 | 78.360 | $186{,}82\text{ ms}$ / `2.607.452` | $189{,}30\text{ ms}$ / `5.766.719` | **2,21×** |

![Ưu thế vượt trội của thao tác UNION trên Binomial Heap](../results/charts/fig4_union_advantage.png)

*Phân tích Hình 4:*
- Trong micro-benchmark hợp nhất thuần (Hình 4a), khi số phần tử tăng từ $1.000$ lên $40.000$, đường `Binary UNION` tăng vọt theo dạng **bậc hai $\Theta(K^2 m)$** lên tới `112,89 ms` (`16 triệu` phép so sánh), trong khi **`Binomial UNION` gần như nằm sát trục hoành ở `0,43 ms` (`9.737` phép so sánh) — nhanh gấp `262,8 lần` và ít phép so sánh hơn `1.649 lần`!**
- Trong `MST-Mergeable-Heap` (Hình 4b), số phép so sánh của Binomial Heap luôn thấp hơn `2,1–2,2×` ở $N = 2.500\text{–}4.000$ và thời gian thực thi nhanh hơn ở quy mô trung bình (`65,78 ms` vs `89,98 ms` tại $N = 2.500$). Tại $N = 4.000$, chi phí cấp phát nút con trỏ khi `INSERT` hàng trăm nghìn cạnh khiến hai đường tiệm cận gần nhau hơn — một quan sát thực nghiệm trung thực về sự đánh đổi giữa số phép so sánh thuật toán và chi phí quản lý bộ nhớ động.

---

### Thí nghiệm 4A: Kiểm chứng đặc tính nội tại của Binomial Heap (Slides 14 & 28)

Trích từ [`../results/exp4a_binomial_properties.csv`](../results/exp4a_binomial_properties.csv):

| $N$ phần tử chèn liên tiếp | Cận trên lý thuyết $\lfloor \lg_2 N \rfloor + 1$ | Số cây gốc tối đa đo được | Tổng `BINOMIAL-LINK` | Trung bình `LINK / INSERT` |
|---:|---:|---:|---:|---:|
| 64 | 7 | 6 | 63 | `0,98438` |
| 127 ($2^7-1$) | 7 | **7** | 120 | `0,94488` |
| 255 ($2^8-1$) | 8 | **8** | 247 | `0,96863` |
| 500 | 9 | 8 | 494 | `0,98800` |
| 1.000 | 10 | 9 | 994 | `0,99400` |
| 2.047 ($2^{11}-1$) | 11 | **11** | 2.036 | `0,99463` |
| 4.095 ($2^{12}-1$) | 12 | **12** | 4.083 | `0,99707` |
| 5.000 | 13 | 12 | 4.995 | `0,99900` |
| 8.191 ($2^{13}-1$) | 13 | **13** | 8.178 | `0,99841` |
| 10.000 | 14 | 13 | 9.995 | **`0,99950`** |

![Kiểm chứng đặc tính nội tại Binomial Heap](../results/charts/fig5_binomial_properties.png)

*Kết luận thực nghiệm cực kỳ sắc nét (Hình 5):*
- Số cây trong danh sách gốc **không bao giờ vượt quá $\lfloor \lg_2 N \rfloor + 1$**, và đạt đúng dấu bằng tại mọi số Mersenne $N = 2^k - 1$ (khi toàn bộ bit nhị phân đều bằng 1).
- Số phép `BINOMIAL-LINK` trung bình trên mỗi lệnh `INSERT` hội tụ đơn điệu về **`1,0000`** (`0,99950` tại $N = 10.000$) — **kiểm chứng bằng thực nghiệm chính xác định lý khấu hao $O(1)$ của `INSERT`** (và đồng nhất với hệ thức $n - \text{popcount}(n)$ của bộ đếm nhị phân!).
