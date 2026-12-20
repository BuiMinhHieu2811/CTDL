# Kế hoạch Thiết kế & Cài đặt Chương trình Ứng dụng

Tài liệu này định nghĩa chi tiết kiến trúc phần mềm, lựa chọn công nghệ, cấu trúc dữ liệu, các thuật toán cần cài đặt và thiết kế giao diện demo chạy trên laptop khi thi kết thúc môn.

---

## 1. Lựa chọn Công nghệ (Tech Stack)

Có 2 phương án khả thi — đề xuất chọn **Phương án A (Python toàn diện)** hoặc **Phương án B (C++ lõi + Python trực quan hóa)**:

| Tiêu chí | Phương án A: **Python 3.11+ (Thuần Python + Streamlit + Plotly)** *(Khuyên dùng cho tốc độ hoàn thiện & tích hợp mượt)* | Phương án B: **C++17 (Core & Benchmark) + Python (Streamlit/Plotly UI)** *(Khuyên dùng nếu muốn tốc độ benchmark tối đa & đúng `struct` Slide 37)* |
|---|---|---|
| **Ưu điểm** | Một ngôn ngữ duy nhất, dễ bảo trì & chia việc cho cả nhóm; cài đặt OOP `BinomialNode` rất rõ ràng; Streamlit + Plotly tạo giao diện 3D cực đẹp, chạy 100% offline. | Tốc độ thực thi cực nhanh ($N = 10.000$ chạy trong ~10–30 ms); đo bộ nhớ & hiệu ứng CPU cache cực chuẩn xác; mã nguồn `struct` khớp 100% Slide 37. |
| **Nhược điểm** | Với $N = 10.000$ và đồ thị rất dày ($|E| > 10^6$), Python thuần có thể mất vài giây (cần cẩn thận phạm vi test đồ thị dày). | Cần biên dịch C++ (`g++`/`MSVC`) và gọi qua CLI/subprocess hoặc `pybind11` từ giao diện Python. |
| **Phù hợp với** | Nhóm mạnh Python, muốn hoàn thành sớm và đầu tư mạnh vào trực quan hóa 3D + phân tích số liệu. | Nhóm có thành viên mạnh C++, muốn benchmark mượt đến $N = 20.000\text{–}50.000$ drone. |

> **Khuyến nghị:** Nhóm nên chốt ngay **Phương án A** (nếu ưu tiên sự gọn gàng, chạy được trên mọi máy Windows/Mac không lo biên dịch, vẫn xử lý mượt $N = 100 \dots 10.000$ trên đồ thị 3D thưa trong $< 1\text{s}$) **HOẶC Phương án B** (nếu muốn phần benchmark C++ đạt hiệu năng native). Toàn bộ thiết kế module bên dưới dùng chung được cho cả hai phương án!

---

## 2. Thiết kế Chi tiết Cấu trúc Dữ liệu Lõi (`src/core/`)

### 2.1. `BinomialNode` và `BinomialHeap` (Bám sát Slides 15–35)
Mỗi nút `BinomialNode` chứa đúng các trường theo quy tắc **Left-Child, Right-Sibling (LCRS)**:
- `key: float` — khóa ưu tiên (trọng số cạnh nhỏ nhất nối đỉnh $v$ vào cây MST, hoặc trọng số cạnh $w(u,v)$ trong `MST-Mergeable-Heap`).
- `value: Any` — dữ liệu phụ (*satellite data*): `drone_id: int` (cho Prim) hoặc `(u, v)` (cho `MST-Mergeable-Heap`).
- `degree: int` — số con trực tiếp của nút ($k$).
- `parent: BinomialNode | None` — con trỏ tới nút cha (`p[x]`).
- `child: BinomialNode | None` — con trỏ tới nút con bên trái nhất (`child[x]`).
- `sibling: BinomialNode | None` — con trỏ tới anh em kế bên phải (`sibling[x]`).

**Các thuộc tính của `BinomialHeap`:**
- `head: BinomialNode | None` — đầu danh sách liên kết đơn các gốc cây nhị thức, sắp xếp tăng dần nghiêm ngặt theo `degree`.
- `size: int` — số phần tử hiện tại $n$.
- `handle_map: dict[int, BinomialNode]` (tùy chọn truyền vào hoặc quản lý trong Prim) — ánh xạ `drone_id -> BinomialNode` giúp truy cập nút trong $O(1)$ cho `DECREASE-KEY` và `DELETE`.
- `stats: HeapStats` — bộ đếm thực nghiệm (`num_inserts`, `num_extract_mins`, `num_decrease_keys`, `num_unions`, `num_links`, `num_key_swaps`, `num_comparisons`, `max_root_list_len`).

**Danh sách phương thức bắt buộc cài đặt chuẩn theo Slide 9:**
1. `make_heap()` — $\Theta(1)$.
2. `minimum()` — duyệt `head` qua `sibling` tìm min — $O(\lg n)$.
3. `_link(y, z)` — gắn cây gốc `y` làm con trái nhất của `z`, tăng `z.degree += 1` — $O(1)$.
4. `_merge_root_lists(h1, h2)` — gộp 2 danh sách gốc theo thứ tự `degree` không giảm — $O(\lg n)$.
5. `union(other_heap)` — gọi `_merge_root_lists`, sau đó duyệt với 3 con trỏ `prev_x`, `x`, `next_x` xử lý đúng **4 trường hợp (Case 1–4, Slide 22–24)** — $O(\lg n)$.
6. `insert(key, value) -> BinomialNode` — tạo heap 1 nút $H'$, gọi `union(H')` — $O(\lg n)$ worst-case, $O(1)$ khấu hao.
7. `extract_min() -> (key, value)` — tìm gốc `min_node` có khóa nhỏ nhất, cắt khỏi danh sách gốc, đảo ngược danh sách con của `min_node` (đồng thời đặt `child.parent = None` cho mọi con!), gán thành $H'$ rồi gọi `union(H')` — $O(\lg n)$.
8. `decrease_key(node, new_key)` — kiểm tra `new_key <= node.key`; gán `node.key = new_key`; lặp nổi lên cha `z = y.parent`:
   - Đổi chỗ `y.key <-> z.key` **VÀ** `y.value <-> z.value`.
   - **Cập nhật ánh xạ:** `handle_map[y.value] = y`, `handle_map[z.value] = z`!
   - *(Cẩn thận: nếu quên cập nhật `handle_map`, lần `decrease_key` sau sẽ sửa nhầm nút khác!)*
9. `delete(node)` — gọi `decrease_key(node, -inf)` rồi `extract_min()` — $O(\lg n)$.
10. `export_structure()` — xuất danh sách các cây $B_k$ dạng JSON/dict để vẽ trực quan rừng nhị thức trong Tab 2!

### 2.2. Biến thể tối ưu (`MinCachedBinomialHeap` — Phần IV)
- Lưu thêm con trỏ `min_ptr: BinomialNode | None`, cập nhật khi `insert`, `union`, `decrease_key`, và tính lại khi `extract_min`.
- Giảm `MINIMUM` từ $O(\lg n)$ xuống **$O(1)$**, cho phép so sánh chi phí duy trì con trỏ trong benchmark.

### 2.3. Các cấu trúc đối chứng (Baselines)
1. **`IndexedBinaryHeap`** (`src/core/binary_heap.py`):
   - Mảng động 0-indexed + mảng vị trí `pos[drone_id]` hỗ trợ `decrease_key` trong $O(\lg n)$ (không dùng `heapq` lazy-deletion của Python để đảm bảo so sánh **công bằng 1-1** về ngữ nghĩa `DECREASE-KEY` với Binomial Heap!).
   - Cài đặt thêm `union(other)` theo chuẩn Binary Heap (ghép mảng + `build_heap` trong $\Theta(n_1 + n_2)$) để đối chứng trong bài toán hợp nhất cụm drone.
2. **`FibonacciHeap`** (`src/core/fibonacci_heap.py`):
   - Cài đặt đầy đủ danh sách vòng kép, cascading cut (`mark`), consolidate để đối chứng bảng lý thuyết Slide 2 & Slide 4 ($O(|E| + |V|\lg|V|)$).
3. **`DisjointSetUnion`** (`src/core/dsu.py`):
   - Path compression + union by rank — dùng trong thuật toán `MST-MERGEABLE-HEAP` (Slide 38).

---

## 3. Thiết kế Mô hình Đồ thị Đàn Drone 3D (`src/graph/`)

### 3.1. Bộ sinh đội hình Drone Show 3D (`formations.py`)
Hỗ trợ sinh tọa độ 3D $(x, y, z)$ và mức pin $b_i \in [0.2, 1.0]$ với seed cố định (đảm bảo lặp lại kết quả):
1. **3D Sphere / Hollow Globe:** Các drone phân bố đều trên mặt cầu (Fibonacci Sphere) — rất phổ biến trong drone show.
2. **Double Helix / Spiral Tower:** Đội hình xoắn ốc 3D nhiều tầng.
3. **3D Star / Heart / Text Grid:** Đội hình nghệ thuật trên mặt phẳng cong hoặc khối 3D.
4. **Multi-Cluster Takeoff (4–8 cụm):** Các tiểu đội drone xuất phát từ nhiều bãi đáp khác nhau rồi bay hội tụ — **kịch bản vàng cho thao tác `UNION`**.
5. **Random 3D Swarm:** Phân bố đều trong hộp $L \times W \times H$ với khoảng cách an toàn tối thiểu $d_{\min}$ (tránh 2 drone trùng nhau).

### 3.2. Xây dựng Đồ thị & Mô hình Trọng số (`swarm_graph.py`)
- **Dựng cạnh nhanh cho $N$ lớn:**
  - Dùng **KD-Tree** (`scipy.spatial.cKDTree` hoặc tự cài **3D Spatial Grid Hashing** kích thước ô $= R_{\max}$) để tìm mọi cặp drone có $d(u,v) \le R_{\max}$ trong thời gian $O(N \cdot k)$ thay vì $O(N^2)$!
  - Hỗ trợ 3 chế độ mật độ đồ thị cho thực nghiệm:
    1. **Sparse (3D Unit Disk / $k$-NN):** mỗi drone nối tới các láng giềng trong tầm $R_{\max}$ hoặc $k \in \{8, 12, 20\}$ láng giềng gần nhất $\Rightarrow |E| = O(|V|)$.
    2. **Medium Density:** tầm phủ sóng lớn hoặc $k = \lfloor \sqrt{N} \rfloor \Rightarrow |E| = \Theta(|V|^{1.5})$.
    3. **Dense Graph:** đồ thị đầy đủ hoặc mật độ 50% $\Rightarrow |E| = \Theta(|V|^2)$ (chạy cho $N \le 2.000$ để xác nhận bậc $O(|V|^2\lg|V|)$ trên Slide 4).
- **Hàm trọng số cạnh $w(u,v)$:**
  - Chế độ 1 (*Euclidean*): $w(u,v) = d(u,v)$.
  - Chế độ 2 (*RF Path-Loss*): $w(u,v) = d(u,v)^2$ (năng lượng truyền tải tỉ lệ bình phương khoảng cách).
  - Chế độ 3 (*Energy + Battery Aware – Phần IV*):
    $$w(u,v) = \alpha \left(\frac{d(u,v)}{R_{\max}}\right)^2 + \beta \left(\frac{1}{b_u} + \frac{1}{b_v}\right)$$
    giúp thuật toán ưu tiên chọn đường truyền qua các drone còn nhiều pin làm nút trung chuyển (relay).

---

## 4. Thiết kế Các Thuật toán MST (`src/algorithms/`)

1. **`prim_mst(graph, root_id, heap_type="binomial")`:**
   - Hỗ trợ chọn `heap_type` $\in$ `{"binomial", "binomial_cached", "binary", "fibonacci"}`.
   - Khởi tạo `key[v] = +inf`, `parent[v] = -1`, `in_mst[v] = False`; đặt `key[root_id] = 0`.
   - Chèn tất cả $|V|$ đỉnh vào Heap và lưu con trỏ vào `handles[v]` (hoặc chèn lazy khi khám phá — *lưu ý: nên bám đúng mã giả Slide 3 là chèn $|V|$ đỉnh trước để khớp hoàn toàn lý thuyết, và có thể ghi chú thêm phiên bản lazy-insert nếu cần*).
   - Lặp `extract_min()`, đánh dấu `in_mst[u] = True`, duyệt `Adj[u]`, nếu `not in_mst[v]` và `w(u,v) < key[v]` thì cập nhật `parent[v] = u`, `key[v] = w(u,v)`, gọi `heap.decrease_key(handles[v], w(u,v))`.
   - Trả về: danh sách cạnh MST, mảng `parent`, tổng trọng số $W(T)$, chiều sâu tối đa (max hop), thống kê số phép toán Heap, và *(khi bật `record_steps=True`)* lịch sử từng bước + snapshot rừng nhị thức để phát lại trên UI!
2. **`mst_mergeable_heap(graph, heap_type="binomial")` (Slide 37–38):**
   - Mỗi đỉnh $v_i$ tạo 1 Binomial Heap $E_i$ chứa các cạnh kề $(v_i, v)$.
   - Dùng DSU quản lý tập đỉnh $V_i$ và danh sách/hàng đợi các thành phần đang hoạt động (kiểu Borůvka theo vòng *round-robin* giúp cây thành phần cân bằng!).
   - Mỗi bước rút cạnh nhỏ nhất `(u, v)` từ $E_i$; dùng `dsu.find(u) != dsu.find(v)` để kiểm tra khác thành phần; thêm `(u, v)` vào MST, hợp nhất DSU và gọi **`E_i = heap_union(E_i, E_j)`**!
3. **`multi_cluster_swarm_merge(clusters, inter_cluster_edges)` (Sáng tạo):**
   - Cho $K$ cụm drone đã khởi tạo heap cạnh biên riêng biệt; hợp nhất các cụm bằng `BINOMIAL-HEAP-UNION` so sánh trực tiếp thời gian với `BinaryHeap.union`.
4. **`dynamic_fault_recovery(graph, current_mst, failed_drones)` (Sáng tạo):**
   - Mô phỏng khi $m$ drone bị hỏng giữa buổi diễn: xác định các nhánh bị đứt khỏi drone gốc, dùng Binomial Heap cục bộ nối lại các thành phần tách rời (sử dụng `INSERT` / `DECREASE-KEY` / `DELETE`) và so sánh thời gian với việc tính lại MST từ đầu.

---

## 5. Thiết kế Ứng dụng Demo Trực quan 3D (`src/app/`)

Sử dụng **Streamlit + Plotly 3D** (chạy lệnh `streamlit run src/app/main.py` hoàn toàn **offline** trên laptop):

- **Sidebar cấu hình chung:** Chọn đội hình 3D, số lượng drone $N$ (10 – 5.000), tầm sóng $R_{\max}$, drone gốc $r$, hàm trọng số (Euclid / RF $d^2$ / Energy-Battery), thuật toán Heap.
- **Tab 1 — Trình mô phỏng Đàn Drone 3D (Live Swarm MST):**
  - Biểu đồ 3D tương tác (xoay 360°, phóng to/thu nhỏ): Drone gốc tô màu đỏ nổi bật, các drone khác tô theo cấp độ hop từ gốc hoặc mức pin, các cạnh MST hiển thị phát sáng.
  - Bảng KPI nhanh: Tổng trọng số $W(T)$, Thời gian chạy (ms), Số bước nhảy tối đa (Max Hops), Bậc lớn nhất (Max Degree), Số cây nhị thức tối đa trong quá trình chạy.
- **Tab 2 — Trực quan hóa Từng bước Binomial Heap (Step-by-Step Inspector):**
  - Dành cho đàn nhỏ ($N = 6 \dots 20$) với thanh trượt bước `Step 0 -> Step N`.
  - Bên trái: đồ thị 3D hiển thị cạnh vừa chọn (vàng), cạnh đang xét (nét đứt), cây MST đã xây (xanh lá).
  - Bên phải: **Sơ đồ Rừng Cây Nhị Thức $B_0, B_1, B_2, \dots$** vẽ bằng Graphviz/Matplotlib/Plotly hiển thị rõ `head[H]`, bậc từng cây, khóa `key[v]` và mã drone tại mỗi nút! *(Cực kỳ ăn điểm khi giảng viên hỏi sâu về cơ chế `UNION` và `DECREASE-KEY`!)*
- **Tab 3 — Sáng tạo: Hợp nhất Tiểu đội (`UNION`) & Khôi phục Sự cố Drone:**
  - Kịch bản 1: Chọn 4 cụm drone cất cánh độc lập $\to$ bấm "Hợp nhất đàn" $\to$ hiển thị cây khung sau khi hợp nhất & so sánh thời gian `UNION` giữa Binomial Heap vs Binary Heap.
  - Kịch bản 2: Bấm "Giả lập sự cố (tắt ngẫu nhiên 5% drone)" $\to$ tô đỏ các drone hỏng, hiển thị các cạnh tái kết nối mới và thời gian khôi phục.
- **Tab 4 — Bảng điều khiển Thực nghiệm (Benchmark Runner):**
  - Cho phép chạy nhanh benchmark ngay lúc bảo vệ (hoặc nạp kết quả đã chạy sẵn từ `results/`), hiển thị biểu đồ so sánh lý thuyết–thực nghiệm.

---

## 6. Chiến lược Kiểm thử Tính đúng đắn (`tests/`)

1. **`test_binomial_heap_invariants.py`:**
   - Viết hàm `assert_valid_binomial_heap(H)` kiểm tra 5 điều kiện sau **mọi** thao tác ngẫu nhiên (10.000 thao tác hỗn hợp `insert`, `extract_min`, `decrease_key`, `delete`, `union`):
     1. Danh sách gốc có bậc tăng nghiêm ngặt (`d_0 < d_1 < ... < d_m`).
     2. Mỗi cây gốc bậc $k$ có đúng $2^k$ nút, chiều cao $k$, con trái-phải có bậc $k-1, k-2, \dots, 0$.
     3. Mọi nút con có `child.parent == node` và `child.key >= node.key` (*min-heap-ordered*).
     4. Tổng số nút bằng `H.size` và số cây gốc $\le \lfloor \lg n \rfloor + 1$.
     5. `handle_map[node.value] is node` với mọi nút trong heap.
2. **`test_mst_correctness.py`:**
   - So sánh kết quả của `Prim (Binomial)`, `Prim (Binomial-Cached)`, `Prim (Binary)`, `Prim (Fibonacci)`, `MST-Mergeable-Heap` và `Kruskal` (đối chứng độc lập) trên 50+ đồ thị ngẫu nhiên và đồ thị drone 3D:
     - Phải có đúng $|V|-1$ cạnh (nếu liên thông), không chu trình, phủ đủ $|V|$ đỉnh.
     - Tổng trọng số $W(T)$ của tất cả các thuật toán phải **bằng nhau** (chênh lệch $< 10^{-9}$).
3. **`test_edge_cases.py`:**
   - Đàn chỉ có 1 drone ($N=1$), 2 drone ($N=2$), các cạnh có trọng số bằng nhau, đồ thị mất liên thông (2–3 cụm rời nhau), giảm khóa về đúng giá trị cũ, xóa nút gốc min vs nút lá sâu nhất.
