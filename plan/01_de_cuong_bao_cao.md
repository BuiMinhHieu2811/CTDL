# Đề cương chi tiết Báo cáo Bài tập lớn (4 Phần theo yêu cầu Giảng viên)

Tài liệu này cụ thể hóa từng mục nhỏ cần viết trong bản **báo cáo in**, đảm bảo độ sâu học thuật bậc Thạc sĩ, trình bày chặt chẽ theo đúng khung 4 phần giảng viên đã giao.

---

## PHẦN I. BÀI TOÁN

### 1.1. Bối cảnh và động cơ
- **Thực tiễn Drone Light Show quy mô lớn:** Các màn trình diễn ánh sáng bằng đàn drone hiện đại (như các sự kiện lễ hội, khai mạc quốc tế) sử dụng từ **500 đến 5.000+ drone** bay đồng thời theo đội hình 3D biến đổi liên tục.
- **Thách thức truyền thông & đồng bộ hóa (Swarm Communication):**
  - Trạm điều khiển mặt đất (GCS) hoặc **1 drone chỉ huy gốc (Master/Root Drone)** cần phân phối lệnh đồng bộ (đổi đội hình, hiệu chỉnh thời gian, cập nhật trạng thái khẩn cấp) đến toàn bộ hàng nghìn drone.
  - Nếu trạm gốc phát trực tiếp tới từng drone (mô hình sao – Star Topology), khoảng cách xa làm công suất phát tăng theo lũy thừa khoảng cách ($P_{tx} \propto d^\gamma$, với $\gamma \in [2, 4]$), gây nhiễu kênh, nghẽn băng thông và cạn pin nhanh.
- **Nhu cầu giải quyết:** Cần xây dựng một **cây truyền dẫn đa chặng (Multi-hop Spanning Tree)** xuất phát từ 1 drone gốc $r$, phủ toàn bộ đàn drone sao cho **tổng chi phí năng lượng / khoảng cách truyền thông là nhỏ nhất** — chính là bài toán **Cây khung nhỏ nhất (Minimum Spanning Tree – MST)**.
- **Ý nghĩa khoa học & thực tiễn:**
  - Giảm tổng năng lượng tiêu thụ của toàn mạng bay, kéo dài thời lượng trình diễn.
  - Giảm công suất phát cực đại trên mỗi drone $\Rightarrow$ giảm nhiễu sóng RF trong không gian chật hẹp.
  - Ứng dụng cấu trúc dữ liệu nâng cao **Binomial Heap** để đảm bảo thời gian tính toán nhanh ($O((|V|+|E|)\lg|V|)$), đáp ứng yêu cầu tái cấu trúc mạng khi đàn drone chuyển đổi đội hình hoặc hợp nhất tiểu đội ($O(\lg n)$ cho `UNION`).

### 1.2. Phát biểu bài toán (Chính xác về mặt toán học)
- **Đầu vào (Input):**
  - Tập $N$ drone $V = \{v_1, v_2, \dots, v_N\}$, mỗi drone $v_i$ được đặc trưng bởi vị trí trong không gian 3D $p_i = (x_i, y_i, z_i) \in \mathbb{R}^3$ và dung lượng pin còn lại $b_i \in (0, 1]$.
  - Một **drone gốc (root drone)** $r \in V$.
  - Bán kính liên lạc vô tuyến tối đa $R_{\max} > 0$ (hoặc danh sách liên kết khả dụng $E$), xác định đồ thị vô hướng có trọng số $G = (V, E, w)$ trong đó:
    $$(u, v) \in E \iff 0 < \|p_u - p_v\|_2 \le R_{\max}$$
  - Hàm trọng số cạnh dương $w: E \to \mathbb{R}^+$, biểu diễn chi phí truyền thông giữa drone $u$ và $v$:
    - *Mô hình chuẩn:* $w(u,v) = \|p_u - p_v\|_2$ (khoảng cách Euclid) hoặc $w(u,v) = \|p_u - p_v\|_2^2$ (suy hao không gian tự do Friis).
    - *Mô hình nâng cao (Phần IV):* $w(u,v) = \alpha \left(\frac{d(u,v)}{R_{\max}}\right)^\gamma + \beta \cdot \text{Penalty}_{\text{battery}}(u,v)$.
- **Đầu ra (Output):**
  - Cây khung nhỏ nhất có gốc tại $r$: $T = (V, E_T)$ với $E_T \subseteq E$, $|E_T| = |V| - 1$, liên thông không chu trình, được biểu diễn bằng mảng cha $\pi[v]$ ($\forall v \in V \setminus \{r\}$, $\pi[r] = \text{NIL}$), sao cho tổng trọng số đạt cực tiểu:
    $$W(T) = \sum_{(u,v) \in E_T} w(u,v) \longrightarrow \min$$
  - Kèm các chỉ số vận hành: tổng chi phí $W(T)$, chiều sâu tối đa của cây (max hop count từ drone gốc), bậc lớn nhất của một drone, và danh sách các drone cô lập (nếu đồ thị không liên thông).

### 1.3. Các giả định
1. **Tọa độ tĩnh theo khung thời gian (Snapshot Model):** Tại mỗi mốc đội hình (keyframe) cần thiết lập cây truyền thông, vị trí 3D của các drone được xem là xác định và không đổi trong suốt quá trình tính toán cây khung (thời gian tính toán cỡ mili-giây, nhỏ hơn rất nhiều so với chu kỳ di chuyển).
2. **Liên kết đối xứng:** Tầm phát sóng và công suất bộ thu phát của các drone là tương đương nhau, nên nếu $u$ liên lạc được với $v$ thì $v$ cũng liên lạc được với $u$ (đồ thị vô hướng).
3. **Tính liên thông:** Với tầm phủ sóng $R_{\max}$ phù hợp (lớn hơn ngưỡng liên thông tới hạn của đội hình), đồ thị $G$ liên thông. *(Ghi chú: Chương trình vẫn xử lý trường hợp đồ thị mất liên thông bằng cách trả về rừng khung nhỏ nhất và cảnh báo khoảng cách cần tăng tầm phát sóng).*
4. **Không xét vật cản động trong không gian mở:** Drone show diễn ra trên bầu trời thoáng (Line-of-Sight – LoS), không bị che khuất địa hình giữa các drone.
5. **Trọng số cạnh dương & hữu hạn:** $w(u,v) > 0, \forall (u,v) \in E$.

### 1.4. Ràng buộc và điều kiện
- **Quy mô dữ liệu:** $N = |V|$ từ vài chục (kiểm thử trực quan) đến **1.000 – 10.000 drone** (quy mô drone show thực tế). Trong mạng 3D có tầm phát sóng $R_{\max}$, bậc trung bình của mỗi drone thường $k \approx 8\text{–}30$ $\Rightarrow$ đồ thị thưa $|E| = O(|V|)$; ngoài ra vẫn khảo sát kịch bản đồ thị dày $|E| = O(|V|^2)$ để kiểm chứng độ phức tạp lý thuyết.
- **Ràng buộc thời gian:** Với $N = 2.000\text{–}5.000$ drone, thuật toán tìm MST phải hoàn thành ở mức **mili-giây đến dưới 1 giây** trên máy tính phổ thông để đáp ứng chuyển cảnh thời gian thực.
- **Ràng buộc bộ nhớ:** Cấu trúc biểu diễn đồ thị dùng **danh sách kề (Adjacency List)** tốn $O(|V| + |E|)$ bộ nhớ (tránh ma trận kề $O(|V|^2)$ sẽ tốn hàng trăm MB khi $N=10.000$). Binomial Heap tốn $O(|V|)$ nút (mỗi nút chỉ lưu 4 con trỏ + khóa + bậc + mã đỉnh).
- **Điều kiện thực tế của drone:** Khoảng cách an toàn tối thiểu $d_{\min} > 0$ (tránh va chạm giữa 2 drone), tầm sóng tối đa $R_{\max}$, và giới hạn số bước nhảy (hop) hoặc bậc liên kết (fan-out) để giảm trễ truyền tin (thảo luận ở Phần IV).

### 1.5. Ví dụ đầu vào, đầu ra và giải thích kết quả
- Thiết kế **1 ví dụ minh họa hoàn chỉnh bằng tay** với **$N = 6$ drone** ($D_0, D_1, D_2, D_3, D_4, D_5$), trong đó $D_0$ là drone gốc, tọa độ 3D cụ thể (để tính ra khoảng cách đẹp, ví dụ 5, 6, 7, 8, 10, 12 mét), $R_{\max} = 13\text{m}$.
- **Trình bày chi tiết trong báo cáo:**
  1. Bảng tọa độ 3D đầu vào & Danh sách cạnh + trọng số $w(u,v)$.
  2. Bảng vết thực thi từng bước (6 bước `EXTRACT-MIN`):
     - Tại mỗi bước ghi rõ: đỉnh $u$ lấy ra, các cạnh $(u,v)$ được duyệt, các thao tác `DECREASE-KEY` gọi lên Binomial Heap, và **sơ đồ cấu trúc các cây nhị thức $B_k$ trong Heap $Q$** (ví dụ ban đầu $n=6 = (110)_2 \Rightarrow$ gồm $B_1$ và $B_2$; sau khi rút $D_0$ còn $n=5 = (101)_2 \Rightarrow$ tách $B_2$, đảo danh sách con, `UNION` tạo $B_0$ và $B_2$...).
  3. Kết quả đầu ra: tập 5 cạnh của MST, mảng cha $\pi[\cdot]$, tổng trọng số tối ưu $W(T)$, hình vẽ 3D cây khung và kiểm chứng không có cây khung nào có tổng trọng số nhỏ hơn (dựa trên tính chất lát cắt – *Cut Property*).

---

## PHẦN II. GIẢI PHÁP

### 2.1. Lý thuyết cơ bản về các cấu trúc dữ liệu và thuật toán sử dụng
Bám sát chính xác ký hiệu và trình tự của `Slides/Lecture 9-BinomHeaps.ppt` và giáo trình CLRS (Chương 19 & Chương 23):
1. **Đống hợp nhất được (Mergeable Heap ADT):** 5 thao tác chuẩn (`MAKE-HEAP`, `INSERT`, `MINIMUM`, `EXTRACT-MIN`, `UNION`) + 2 thao tác mở rộng (`DECREASE-KEY`, `DELETE`). Bảng so sánh độ phức tạp giữa Binary Heap, Binomial Heap và Fibonacci Heap (Slide 2 & Slide 39).
2. **Cây nhị thức $B_k$ (Binomial Tree):**
   - Định nghĩa đệ quy $B_0$ và $B_k$ từ hai cây $B_{k-1}$ (Slide 6–7).
   - **Bổ đề 4 tính chất của $B_k$** (số nút $2^k$, chiều cao $k$, số nút ở độ sâu $i$ là $\binom{k}{i}$, bậc gốc là $k$ và các cây con từ trái sang phải là $B_{k-1}, \dots, B_0$) kèm **chứng minh quy nạp đầy đủ** (Slide 8–11).
   - Hệ quả: Bậc tối đa của một nút trong cây/đống $n$ nút là $\lfloor \lg n \rfloor$ (Slide 12).
3. **Đống nhị thức $H$ (Binomial Heap):**
   - Hai tính chất bất biến: (1) mọi cây thỏa *min-heap-ordered*; (2) với mỗi bậc $k \ge 0$ có **nhiều nhất một** cây $B_k$ (Slide 13).
   - Mối liên hệ với biểu diễn nhị phân của $n$: $H$ có tối đa $\lfloor \lg n \rfloor + 1$ cây nhị thức (Slide 14).
   - Biểu diễn bộ nhớ **Con trái – Anh em phải (Left-Child, Right-Sibling – LCRS)** (Slide 15–17): `p[x]`, `child[x]`, `sibling[x]`, `degree[x]`, `key[x]`, `head[H]`.
4. **Cơ sở lý thuyết bài toán MST & Thuật toán Prim:**
   - Tính chất lát cắt (*Cut Property* – Định lý an toàn của cạnh nhẹ nhất).
   - Nguyên lý mở rộng tham lam từ 1 đỉnh gốc $r$ của Prim.

### 2.2. Cấu trúc dữ liệu và thuật toán chính sử dụng giải quyết bài toán
1. **Chi tiết các thao tác Binomial Heap (Mã giả + Hình minh họa + Phân tích độ phức tạp):**
   - `BINOMIAL-LINK(y, z)` — $O(1)$ (Slide 20).
   - `BINOMIAL-HEAP-MERGE(H1, H2)` — $O(\lg n)$ (Slide 21).
   - `BINOMIAL-HEAP-UNION(H1, H2)` với phân tích rõ **4 trường hợp** (`Case 1` đến `Case 4`) — $O(\lg n)$ (Slide 22–27).
   - `BINOMIAL-HEAP-INSERT(H, x)` — $O(\lg n)$ worst-case, **và phân tích bổ sung độ phức tạp khấu hao $O(1)$** khi chèn liên tiếp $n$ phần tử (tương tự bộ đếm nhị phân — tăng chiều sâu học thuật bậc Thạc sĩ!).
   - `BINOMIAL-HEAP-EXTRACT-MIN(H)` (tìm gốc min, tháo khỏi danh sách gốc, đảo ngược danh sách con thành $H'$, gọi `UNION(H, H')`) — $O(\lg n)$ (Slide 29–31).
   - `BINOMIAL-HEAP-DECREASE-KEY(H, x, k)` (nổi khóa lên cha) — $O(\lg n)$ (Slide 32–34).
     - **Điểm kỹ thuật quan trọng cần nhấn mạnh:** Do Binomial Heap không hỗ trợ `SEARCH` hiệu quả (Slide 5), chương trình duy trì mảng con trỏ **`node_ptr[v]`** ánh xạ trực tiếp từ mã drone $v \to$ con trỏ nút $x$ trong Heap. Khi `DECREASE-KEY` đổi chỗ khóa và dữ liệu phụ (`drone_id`) giữa nút $y$ và cha $z$ (Slide 33 dòng 8), **bắt buộc cập nhật đồng bộ `node_ptr[y.drone_id] = y` và `node_ptr[z.drone_id] = z`** để mọi lần `DECREASE-KEY` kế tiếp luôn truy cập đúng nút trong $O(1)$!
   - `BINOMIAL-HEAP-DELETE(H, x)` — $O(\lg n)$ (Slide 35).
2. **Thuật toán chính: `DRONE-SWARM-MST-PRIM(G, w, r)` sử dụng Binomial Heap:**
   - Mã giả đầy đủ, chỉnh sửa chính xác dòng $\pi[v] \leftarrow u$ (lưu ý Slide 3 ghi nhầm $w(u,v)$).
   - Phân tích chi tiết từng dòng:
     - Khởi tạo $|V|$ nút và chèn vào Binomial Heap: $|V|$ lần `INSERT` $\Rightarrow O(|V|)$ khấu hao (hoặc $O(|V|\lg|V|)$ trường hợp xấu nhất).
     - Vòng lặp `while`: $|V|$ lần `EXTRACT-MIN` $\Rightarrow O(|V|\lg|V|)$.
     - Duyệt danh sách kề: tối đa $2|E|$ cạnh, tối đa $|E|$ lần `DECREASE-KEY` $\Rightarrow O(|E|\lg|V|)$.
     - **Tổng độ phức tạp thời gian:** $O((|V| + |E|)\lg|V|)$.
       - Với đồ thị đàn drone 3D thưa ($|E| = O(|V|)$): **$O(|V|\lg|V|)$**.
       - Với đồ thị dày ($|E| = O(|V|^2)$): **$O(|V|^2\lg|V|)$**.
     - **Độ phức tạp không gian:** $O(|V| + |E|)$ cho đồ thị + $O(|V|)$ cho Binomial Heap và mảng `node_ptr`, `in_mst`, `parent`.
3. **Thuật toán mở rộng: `MST-MERGEABLE-HEAP(G)` cho kịch bản hợp nhất tiểu đội drone (Slide 37–38):**
   - Trình bày cấu trúc `BinomialEdge` (Slide 37) kết hợp `Disjoint Set Union (DSU)`.
   - Phân tích độ phức tạp $O(|E|\lg|V|)$ và chứng minh lợi thế của `BINOMIAL-HEAP-UNION` ($O(\lg n)$) so với Binary Heap ($\Theta(n)$).

---

## PHẦN III. CHƯƠNG TRÌNH VÀ ĐÁNH GIÁ

### 3.1. Cấu trúc của chương trình
- Sơ đồ kiến trúc phân tầng (Core Data Structures $\to$ Drone Graph Engine $\to$ MST Solvers $\to$ Benchmark Suite & 3D Visualization UI).
- Bảng mô tả các module/class chính, kiểu dữ liệu, và luồng dữ liệu từ file đầu vào (tọa độ 3D drone) $\to$ dựng đồ thị (KD-Tree) $\to$ chạy thuật toán $\to$ kết quả MST & trực quan hóa.
- Cơ chế kiểm thử tính đúng đắn (Unit tests + kiểm tra bất biến Binomial Heap + đối chiếu tổng trọng số MST giữa 3 phiên bản Prim và thuật toán Kruskal/Mergeable-Heap).

### 3.2. Đánh giá thực nghiệm và so sánh với phân tích lý thuyết
*(Chi tiết kịch bản nằm trong [`03_ke_hoach_thuc_nghiem.md`](./03_ke_hoach_thuc_nghiem.md))*
- Mô tả cấu hình phần cứng/phần mềm máy chạy thực nghiệm.
- Kết quả trên nhiều bộ dữ liệu kích thước khác nhau ($N = 100 \dots 10.000$), nhiều mật độ cạnh (thưa 3D UDG, $k$-NN, trung bình, dày), mỗi bộ chạy lặp lại $10\text{–}30$ lần (báo cáo Mean $\pm$ Std).
- **4 nhóm phân tích bắt buộc có biểu đồ:**
  1. Thời gian chạy & Bộ nhớ của `Prim + Binomial Heap` khi tăng $N$ (đồ thị thưa vs đồ thị dày).
  2. **So sánh thực nghiệm với lý thuyết:** Biểu đồ tỉ số $T(N) / ((|V|+|E|)\lg|V|)$ và phân tích hệ số tương quan $R^2$; kiểm chứng số lượng cây trong root-list luôn $\le \lfloor\lg N\rfloor + 1$ và số phép `BINOMIAL-LINK` trung bình trên mỗi `INSERT` $\approx 1$ (xác nhận độ phức tạp khấu hao $O(1)$!).
  3. **So sánh giữa các cấu trúc Heap trong Prim:** `Binomial Heap` vs `Binary Heap` vs `Fibonacci Heap` — phân tích thẳng thắn & khoa học về **hằng số ẩn (constant factor)** và **CPU cache locality** (tại sao Binary Heap mảng có thể nhanh hơn Binomial Heap con trỏ trong Prim thuần dù cùng bậc $O((V+E)\lg V)$).
  4. **Đối chứng thao tác `UNION` (`MST-Mergeable-Heap` / Multi-Cluster Merge):** Chứng minh bằng thực nghiệm khi cần hợp nhất nhiều cụm drone, **Binomial Heap vượt trội rõ rệt so với Binary Heap** đúng như lý thuyết $O(\lg n)$ vs $\Theta(n)$.

---

## PHẦN IV. TÍNH SÁNG TẠO CỦA GIẢI PHÁP

*(Chi tiết kỹ thuật nằm trong [`04_tinh_sang_tao_va_bao_ve.md`](./04_tinh_sang_tao_va_bao_ve.md))*
Trình bày rõ **4 điểm sáng tạo có chiều sâu thuật toán và giá trị thực tiễn cao**:
1. **Mô hình trọng số đa tiêu chí gắn với vật lý truyền thông Drone 3D (Energy & Battery-Aware RF Model):** Kết hợp suy hao truyền sóng $d^\gamma$ và trọng số phạt pin yếu để bảo vệ các drone sắp cạn pin không phải làm nút trung chuyển gánh nhiều nhánh con.
2. **Khai thác trọn vẹn sức mạnh `UNION` $O(\lg n)$ qua bài toán Hợp nhất Tiểu đội Drone (Multi-Cluster Swarm Merge):** Kết nối liền mạch thuật toán Prim từ 1 gốc với `MST-Mergeable-Heap` (Slide 38) khi nhiều cụm drone cất cánh riêng lẻ rồi hợp nhất trên không.
3. **Cơ chế Khôi phục động khi Drone gặp sự cố / Bổ sung Drone dự phòng (Dynamic Fault-Tolerance):** Tận dụng trực tiếp `DELETE`, `INSERT`, `DECREASE-KEY` của Binomial Heap để xử lý mất nút/thêm nút dự phòng và so sánh hiệu năng khôi phục cục bộ vs chạy lại toàn bộ.
4. **Cải tiến kỹ thuật `Min-Cached Binomial Heap` & Công cụ trực quan hóa 3D + Rừng Nhị thức trực tiếp:** Lưu thêm con trỏ `min_node` (giảm `MINIMUM` xuống $O(1)$) kết hợp hệ thống mô phỏng 3D tương tác hiển thị đồng thời đàn drone hàng nghìn con và cấu trúc nội tại của Binomial Heap theo từng bước.
