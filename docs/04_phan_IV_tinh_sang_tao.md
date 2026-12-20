# PHẦN IV. TÍNH SÁNG TẠO CỦA GIẢI PHÁP

Ở bậc Thạc sĩ, giá trị của bài tập lớn không chỉ dừng lại ở việc cài đặt đúng cấu trúc dữ liệu **Binomial Heap** và chạy thuật toán **Prim** cơ bản, mà cần giải quyết các thách thức thực tế của **mạng truyền thông đàn drone** và chứng minh được **ưu thế đặc trưng** của cấu trúc dữ liệu đã chọn. Nhóm triển khai **4 điểm sáng tạo cốt lõi** đi kèm số liệu thực nghiệm kiểm chứng đầy đủ.

---

## 4.1. Sáng tạo 1: Hợp nhất Đa tiểu đội Drone (*Multi-Cluster Swarm Merge*) — Khai thác trọn vẹn `UNION` $O(\lg n)$

- **Vấn đề đặt ra:** Nếu chỉ chạy Prim thuần từ 1 đỉnh gốc, phép toán đặc trưng nhất của Binomial Heap là `UNION` ($O(\lg n)$) chỉ được gọi ẩn bên trong `INSERT` và `EXTRACT-MIN`, làm mờ đi lợi thế rõ rệt so với Binary Heap ($\Theta(n)$).
- **Giải pháp sáng tạo:** Gắn kết liền mạch cả hai mạch thuật toán trong `Lecture 9-BinomHeaps.ppt` (**Prim ở Slides 3–4** và **`MST-MERGEABLE-HEAP` ở Slides 37–38**) vào bài toán thực tế khi hàng nghìn drone được triển khai từ $K$ bãi đáp/tiểu đội cất cánh độc lập rồi bay hội tụ trên không trung. Mỗi tiểu đội quản lý đống cạnh biên bằng một `BinomialHeap` riêng; khi hội tụ, các đống được hợp nhất trực tiếp bằng **`BINOMIAL-HEAP-UNION`** thay vì phải xây dựng lại toàn bộ đống mảng.
- **Kết quả kiểm chứng:** Như đã trình bày tại Thí nghiệm 3 (Hình 4), khi hợp nhất 800 cụm thành $40.000$ phần tử, Binomial Heap đạt tốc độ nhanh gấp **`262,8 lần`** so với Binary Heap (`0,43 ms` vs `112,89 ms`) và giảm **`1.649 lần`** số phép so sánh khóa.

---

## 4.2. Sáng tạo 2: Mô hình Trọng số Đa tiêu chí Nhận thức Năng lượng RF & Pin (*Energy & Battery-Aware*)

- **Vấn đề đặt ra:** Hàm trọng số khoảng cách Euclid thuần $w(u, v) = d(u, v)$ chỉ tối ưu chiều dài liên kết, dễ buộc các drone còn ít pin (ví dụ $< 35\%$) làm nút trung chuyển gánh nhiều nhánh con — gây nguy cơ sập nguồn sớm và làm đứt gãy cả một nhánh lớn của đàn drone.
- **Giải pháp sáng tạo:** Thiết kế hàm trọng số tích hợp suy hao truyền sóng không gian tự do Friis ($\propto d^2$) và hệ số phạt năng lượng pin còn lại:
  $$w(u, v) = \alpha \left(\frac{d(u, v)}{R_{\max}}\right)^2 \cdot 100 + \beta \left(\frac{1}{b_u} + \frac{1}{b_v}\right) \cdot 10 \qquad (\alpha = 0{,}7,\; \beta = 0{,}3)$$
  Thuật toán **Prim + Binomial Heap** vẫn giữ nguyên cấu trúc và độ phức tạp $O((|V|+|E|)\lg|V|)$, nhưng tự động "lái" các đường trục chuyển tiếp qua những drone còn nhiều pin và đẩy các drone pin yếu ra vị trí nút lá (bậc 1).
- **Kết quả thực nghiệm ([`../results/exp4b_battery_awareness.csv`](../results/exp4b_battery_awareness.csv)):**

| $N$ | Mô hình trọng số | Tổng khoảng cách (m) | Max Hop từ gốc | Bậc TB drone pin yếu ($<35\%$) | Số drone pin yếu làm trung chuyển (bậc $\ge 2$) | Mức giảm relay pin yếu |
|---:|---|---:|---:|---:|---:|---:|
| 500 | Euclid thuần | 6.501,3 | 103 | 2,02 | 57 | — |
| 500 | **Energy + Battery** | 6.580,6 (`+1,22%`) | **51** (`-50,5%`) | **1,03** | **2** | **-96,5%** |
| 1.000 | Euclid thuần | 12.865,4 | 137 | 1,96 | 130 | — |
| 1.000 | **Energy + Battery** | 13.051,6 (`+1,45%`) | **102** (`-25,5%`) | **1,09** | **13** | **-90,0%** |
| 2.000 | Euclid thuần | 25.860,8 | 238 | 1,99 | 268 | — |
| 2.000 | **Energy + Battery** | 26.209,6 (`+1,35%`) | **187** (`-21,4%`) | **1,10** | **28** | **-89,6%** |
| **5.000** | Euclid thuần | 64.815,9 | 417 | 1,99 | 645 | — |
| **5.000** | **Energy + Battery** | **65.770,6 (`+1,47%`)** | **212 (`-49,2%`)** | **1,06** | **42** | **-93,5%** |

*Điểm nổi bật kép:* Không chỉ giảm tới **`89,6% – 96,5%`** số drone pin yếu phải gánh tải chuyển tiếp (bậc trung bình ép sát về `1,06` — gần như thuần nút lá!), mô hình đề xuất còn giúp **cắt giảm `21% – 50%` chiều sâu cây (`max_hop_depth`)**, rút ngắn gần một nửa độ trễ truyền lệnh đồng bộ toàn đàn mà chỉ đánh đổi **`< 1,5%`** tổng chiều dài liên kết!

---

## 4.3. Sáng tạo 3: Cơ chế Tự phục hồi Động khi Drone gặp Sự cố (*Dynamic Fault Recovery*)

- **Vấn đề đặt ra:** Khi $0{,}5\% \text{–} 5\%$ drone gặp sự cố giữa màn trình diễn, cây MST bị tách thành nhiều thành phần rời nhau cần được khâu nối lại ngay lập tức.
- **Giải pháp sáng tạo:** Tận dụng tính chất lát cắt (*Cut Property*) và `BinomialHeap` cục bộ: giữ nguyên toàn bộ các cạnh MST còn sống sót, xác định các thành phần bị tách bằng DSU, chỉ nạp các cạnh cầu nối khác thành phần vào một `BinomialHeap` và rút cạnh nhẹ nhất nối lại thành cây khung hoàn chỉnh (*Incremental Local Repair*).
- **Kết quả thực nghiệm ([`../results/exp4c_fault_recovery.csv`](../results/exp4c_fault_recovery.csv)):**

| $N$ | Tỉ lệ hỏng | Drone hỏng | Thành phần tách | Cầu nối mới | Khôi phục cục bộ (ms) | Chạy lại Prim (ms) | Tăng tốc | Sai lệch trọng số vs tối ưu |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 5.000 | 0,5% | 25 | 25 | 24 | **2,667** | 8,508 | **3,19×** | **`0,000%`** |
| 5.000 | 1,0% | 50 | 50 | 49 | **4,683** | 8,000 | **1,71×** | **`0,000%`** |
| 5.000 | 2,0% | 100 | 96 | 95 | **9,540** | 10,278 | **1,08×** | **`0,000%`** |
| 5.000 | 5,0% | 250 | 238 | 237 | 12,567 | **9,639** | 0,77× | **`0,000%`** |

![Hiệu quả mô hình Energy-Battery Aware và Khôi phục sự cố động](../results/charts/fig6_creativity_battery_fault.png)

*Phân tích sâu sắc (Hình 6b):*
1. **Bảo toàn tính tối ưu tuyệt đối (`0,000%` sai lệch):** Do giữ lại các cạnh sống sót của MST cũ và chỉ bổ sung cạnh nhẹ nhất băng qua lát cắt, cây khung sau khôi phục **trùng khớp 100% trọng số tối ưu** với việc chạy lại Prim từ đầu trên đồ thị còn sống!
2. **Phát hiện ngưỡng giao cắt (*Crossover Point*):** Ở quy mô hỏng nhỏ thực tế ($\le 2\%$ số drone), khôi phục cục bộ **nhanh hơn tới `3,19×`**. Tuy nhiên khi tỉ lệ hỏng vọt lên `5%` (250 drone), thao tác quét toàn bộ danh sách cạnh để lọc cạnh cầu khiến khôi phục cục bộ chạm ngưỡng giao cắt (`12,57 ms` vs `9,64 ms`) — chỉ ra rõ quy tắc chuyển mạch tối ưu trong hệ thống điều khiển thật (*lỗi $\le 2\%$ dùng sửa cục bộ, lỗi diện rộng $> 2\%$ kích hoạt tính lại Prim toàn phần*).

---

## 4.4. Sáng tạo 4: Biến thể `Min-Cached Binomial Heap` & Công cụ Trực quan hóa kép (3D Swarm + Live Binomial Forest)

1. **Cải tiến kỹ thuật `Min-Cached Binomial Heap`:** Bổ sung con trỏ `min_cache_` để giảm độ phức tạp của `MINIMUM(H)` từ **$O(\lg n)$ xuống $O(1)$** (cài đặt bằng tham số template `CacheMin` ngay trong [`binomial_heap.hpp`](../source/cpp/core/binomial_heap.hpp), không trùng lặp mã nguồn). Kết quả Thí nghiệm 1 chứng minh sự đánh đổi rất rõ: với bài toán Prim vốn chỉ gọi `EXTRACT-MIN` chứ không gọi `MINIMUM` lặp lại, `Min-Cached` có thời gian tương đương bản chuẩn (`30,8 ms` vs `26,7 ms` tại $N=10.000$), nhưng sẽ mang lại lợi thế lớn cho các ứng dụng truy vấn phần tử ưu tiên cao nhất liên tục.
2. **Hệ thống Demo 3D tương tác & Soi cấu trúc nội tại (`source/python/app.py`):** Cho phép giảng viên trực tiếp xoay/zoom đàn drone hàng nghìn con trong không gian 3D (tô màu theo số bước nhảy *hop*, mức pin hoặc tiểu đội), **đồng thời kéo thanh trượt bước để quan sát trực tiếp Rừng cây nhị thức $B_0, B_1, B_2, \dots$** biến đổi sau từng lệnh `EXTRACT-MIN` và `DECREASE-KEY`, demo hợp nhất tiểu đội và giả lập sự cố ngay trên laptop mà **không cần Internet**.

---

## 4.5. Tài liệu tham khảo

1. **Bài giảng môn học:** `Slides/Lecture 9-BinomHeaps.ppt` và `Slides/Lecture 11-Binary, BinomHeaps-Prim-Dijkstra.ppt` — *Cấu trúc dữ liệu và Thuật toán nâng cao*.
2. **T. H. Cormen, C. E. Leiserson, R. L. Rivest, C. Stein (CLRS)**, *Introduction to Algorithms* (3rd / 4th ed.), Chapter 19 (*Binomial Heaps* — 2nd ed. / *Fibonacci Heaps*) và Chapter 23 (*Minimum Spanning Trees*), MIT Press.
3. **J. Vuillemin (1978)**, *"A data structure for manipulating priority queues"*, Communications of the ACM, 21(4), 309–315.
4. **R. C. Prim (1957)**, *"Shortest connection networks and some generalizations"*, Bell System Technical Journal, 36(6), 1389–1401.
5. **M. L. Fredman & R. E. Tarjan (1987)**, *"Fibonacci heaps and their uses in improved network optimization algorithms"*, Journal of the ACM, 34(3), 596–615.
6. **G. D. S. Ram & K. V. S. Rao**, *Energy-aware spanning tree routing in multi-hop wireless drone/UAV swarm networks* (mô hình suy hao kênh không gian tự do Friis $P_{tx} \propto d^{\gamma}$).

---

## Phụ lục: Hướng dẫn chạy demo trực tiếp khi thi kết thúc môn

```powershell
# 1. Kiểm tra biên dịch và chạy toàn bộ bộ kiểm thử bất biến
powershell -ExecutionPolicy Bypass -File D:\ctdl\source\build.ps1
D:\ctdl\source\bin\test_suite.exe

# 2. Chạy thử nghiệm 1 kịch bản bất kỳ từ CLI (xuất JSON)
D:\ctdl\source\bin\drone_mst.exe --mode demo --formation sphere --n 2000 --algo prim_binomial --weight energy_battery

# 3. Khởi động giao diện Demo 3D tương tác (yêu cầu đã cài streamlit & plotly)
pip install -r D:\ctdl\source\python\requirements.txt
streamlit run D:\ctdl\source\python\app.py
```

*Gợi ý bộ câu hỏi phản biện & hướng trả lời đã chuẩn bị sẵn tại [`../plan/04_tinh_sang_tao_va_bao_ve.md`](../plan/04_tinh_sang_tao_va_bao_ve.md).*
