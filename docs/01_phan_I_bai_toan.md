# PHẦN I. BÀI TOÁN

## 1.1. Bối cảnh và động cơ

Trong những năm gần đây, các màn trình diễn ánh sáng bằng đàn thiết bị bay không người lái (*drone light show*) đã trở thành hình thức nghệ thuật công nghệ cao phổ biến tại các lễ hội, sự kiện thể thao và khai mạc quốc tế. Quy mô của mỗi màn trình diễn thường dao động từ **vài trăm đến hàng nghìn drone** (thậm chí trên 5.000 drone) bay đồng thời trong không gian ba chiều (3D) để tạo thành các đội hình hình cầu, xoắn ốc, biểu tượng hoặc chữ nổi thay đổi liên tục theo kịch bản thời gian.

Để toàn bộ đàn drone bay đồng bộ, an toàn và chuyển đổi đội hình chính xác, một **drone chỉ huy gốc (Master/Root Drone)** — hoặc nút cầu nối nối trực tiếp với trạm điều khiển mặt đất (*Ground Control Station – GCS*) — cần phát tán lệnh điều khiển, tín hiệu đồng bộ thời gian (*time sync*) và các bản tin trạng thái khẩn cấp tới tất cả các drone còn lại trong đàn. Có hai mô hình tổ chức mạng truyền thông cơ bản:

1. **Mô hình hình sao (Star Topology — phát trực tiếp 1-nhiều từ gốc):** Drone gốc phát sóng trực tiếp tới từng drone ở xa. Theo mô hình suy hao không gian tự do Friis, công suất phát tối thiểu tăng theo lũy thừa của khoảng cách ($P_{tx} \propto d^{\gamma}$, với $\gamma \in [2, 4]$). Khi đàn drone trải rộng hàng trăm mét trên bầu trời, các liên kết xa tiêu thụ năng lượng rất lớn, gây nhiễu chéo kênh vô tuyến (RF interference) và làm cạn nhanh pin của drone gốc.
2. **Mô hình cây truyền dẫn đa chặng (Multi-hop Spanning Tree):** Bắt đầu từ **1 drone gốc $r$**, tín hiệu được chuyển tiếp (*relay*) qua các drone lân cận gần nhau nhất sao cho mỗi drone trong đàn nhận được lệnh qua một đường truyền duy nhất không tạo chu trình (tránh bão broadcast – *broadcast storm*).

Bài toán thiết kế cây truyền dẫn đa chặng từ 1 drone gốc phủ toàn bộ $N$ drone với **tổng chi phí khoảng cách/năng lượng truyền thông nhỏ nhất** chính là bài toán **Cây khung nhỏ nhất (Minimum Spanning Tree – MST)** kinh điển trong lý thuyết đồ thị.

**Ý nghĩa thực tiễn và học thuật của đề tài:**
- **Tiết kiệm năng lượng & giảm nhiễu RF:** Cực tiểu hóa tổng chi phí liên kết giúp giảm công suất phát cực đại trên mỗi drone, hạn chế nhiễu sóng trong không gian bay dày đặc và kéo dài thời lượng trình diễn.
- **Khả năng mở rộng thời gian thực cho hàng nghìn drone:** Khi đàn drone chuyển đổi đội hình (từ hình cầu sang xoắn ốc, hoặc khi nhiều tiểu đội cất cánh từ các bãi đáp khác nhau bay hội tụ), cây truyền thông cần được tính toán hoặc hợp nhất trong thời gian cỡ **mili-giây**. Việc ứng dụng cấu trúc dữ liệu nâng cao **Binomial Heap** (Slide 9) giúp thuật toán **Prim** đạt độ phức tạp $O((|V|+|E|)\lg|V|)$ — rút xuống **$O(|V|\lg|V|)$** trên đồ thị không gian 3D thưa — đồng thời mang lại thao tác hợp nhất **`UNION` trong $O(\lg n)$** vượt trội hoàn toàn so với Binary Heap ($\Theta(n)$).

---

## 1.2. Phát biểu bài toán

### Đầu vào (Input)
- Một tập hữu hạn gồm $N$ drone $V = \{v_0, v_1, \dots, v_{N-1}\}$, trong đó mỗi drone $v_i$ được mô tả bởi bộ thông tin:
  - Tọa độ 3D tại thời điểm xét: $p_i = (x_i, y_i, z_i) \in \mathbb{R}^3$ (đơn vị: mét).
  - Tỉ lệ dung lượng pin còn lại: $b_i \in (0, 1]$ (tức $b_i \in [25\%, 100\%]$ trong mô phỏng).
  - Nhãn tiểu đội/cụm: $c_i \in \{0, 1, \dots, K-1\}$ (phục vụ kịch bản hợp nhất đa tiểu đội ở Phần IV).
- Một **drone gốc (root/master drone)** $r \in V$ (mặc định $r = v_0$).
- Bán kính phủ sóng vô tuyến tối đa $R_{\max} > 0$, xác định **đồ thị vô hướng liên kết khả dụng** $G = (V, E, w)$ (*3D Unit Disk Graph*) với tập cạnh:
  $$E = \bigl\{\{u, v\} \subseteq V \mid u \neq v \;\text{ và }\; 0 < d(u, v) \le R_{\max}\bigr\}$$
  trong đó $d(u, v) = \|p_u - p_v\|_2 = \sqrt{(x_u - x_v)^2 + (y_u - y_v)^2 + (z_u - z_v)^2}$ là khoảng cách Euclid 3D.
- Hàm trọng số cạnh dương $w: E \to \mathbb{R}^+$. Chương trình hỗ trợ ba chế độ trọng số:
  1. **Euclid chuẩn:** $w(u, v) = d(u, v)$ (tổng chiều dài liên kết tối thiểu, thuận tiện kiểm chứng bằng tay).
  2. **Suy hao RF không gian tự do (Friis Path-Loss):** $w(u, v) = d(u, v)^2$.
  3. **Energy & Battery-Aware (Đề xuất sáng tạo ở Phần IV):**
     $$w(u, v) = \alpha \left(\frac{d(u, v)}{R_{\max}}\right)^2 \cdot 100 + \beta \left(\frac{1}{b_u} + \frac{1}{b_v}\right) \cdot 10, \quad (\alpha = 0{,}7,\; \beta = 0{,}3)$$

### Đầu ra (Output)
- Một **cây khung nhỏ nhất có gốc tại $r$**: $T = (V, E_T)$ với $E_T \subseteq E$, $|E_T| = |V| - 1$, liên thông và không chứa chu trình, được biểu diễn bằng mảng đỉnh cha $\pi[v]$ ($\pi[r] = \text{NIL}$, $\pi[v] = u$ nếu cạnh $(u, v) \in E_T$ dẫn từ gốc $r$ đến $v$), sao cho tổng trọng số đạt giá trị cực tiểu:
  $$W(T) = \sum_{(u, v) \in E_T} w(u, v) \longrightarrow \min$$
- Các chỉ số đánh giá chất lượng mạng bay đi kèm:
  - Tổng trọng số $W(T)$ và tổng khoảng cách vật lý $\sum_{(u,v)\in E_T} d(u,v)$ (m).
  - Chiều sâu lớn nhất của cây (*max hop depth*): số bước chuyển tiếp xa nhất từ drone gốc $r$ đến một drone lá.
  - Bậc lớn nhất của một nút (*max degree*): số liên kết vô tuyến tối đa mà một drone phải duy trì.
  - Trạng thái liên thông (`is_connected`) và số drone kết nối được tới gốc (`connected_vertices`). Trong trường hợp đồ thị bị mất liên thông do $R_{\max}$ quá nhỏ, thuật toán Prim từ gốc $r$ trả về cây khung nhỏ nhất của thành phần chứa $r$ và báo cáo các drone bị cô lập (đồng thời `MST-MERGEABLE-HEAP` trả về rừng khung nhỏ nhất *MSF* của toàn bộ đàn).

---

## 1.3. Các giả định

Để mô hình hóa chặt chẽ và giới hạn phạm vi bài toán phù hợp với mục tiêu thuật toán:

1. **Mô hình ảnh chụp tĩnh theo khung đội hình (Snapshot Model):** Tại mỗi mốc đội hình (*keyframe*) cần dựng cây truyền dẫn, tọa độ 3D của các drone được coi là cố định trong suốt thời gian thuật toán thực thi (thực tế chỉ tốn vài mili-giây đến vài chục mili-giây với $1.000\text{–}10.000$ drone, nhỏ hơn rất nhiều so với chu kỳ cập nhật vị trí).
2. **Liên kết vô tuyến đối xứng:** Các drone sử dụng phần cứng thu–phát tương đương nên tầm sóng và độ lợi anten là như nhau theo cả hai chiều $\Rightarrow$ đồ thị $G$ là đồ thị vô hướng.
3. **Không gian bay thoáng (Line-of-Sight – LoS):** Drone show diễn ra trên bầu trời mở nên không có vật cản địa hình lớn che khuất tín hiệu giữa hai drone trong bán kính $R_{\max}$.
4. **Trọng số cạnh dương và hữu hạn:** Mọi cạnh hợp lệ đều có $w(u, v) > 0$ và không có hai drone trùng tọa độ ($d(u, v) > 0$).
5. **Độ trễ chuyển tiếp và nhiễu đồng kênh:** Trong bài toán MST cơ bản, chi phí được quy về hàm trọng số cạnh $w(u,v)$; các ràng buộc chất lượng dịch vụ thực tế (bảo vệ drone pin yếu, khôi phục khi mất drone) được tích hợp riêng ở Phần IV.

---

## 1.4. Ràng buộc và điều kiện

- **Quy mô dữ liệu:** Hỗ trợ từ các đàn nhỏ ($N = 6\text{–}20$) phục vụ kiểm chứng trực quan từng bước cho tới các màn drone show cỡ lớn (**$N = 1.000 \to 10.000$ drone**).
- **Tính thưa tự nhiên của đồ thị không gian 3D:** Do mỗi drone phải giữ khoảng cách an toàn tối thiểu $d_{\min} > 0$ (chống va chạm cánh quạt) và có tầm phát sóng hữu hạn $R_{\max}$, theo bổ đề đóng gói hình cầu trong $\mathbb{R}^3$, số láng giềng tối đa trong bán kính $R_{\max}$ bị chặn bởi một hằng số $k$ phụ thuộc $(R_{\max}/d_{\min})^3$. Do đó trong điều kiện thực tế, đồ thị có $|E| = O(|V|)$ (trong thực nghiệm Thí nghiệm 1 với đội hình cầu 3D, bậc trung bình $\approx 10$, tức $|E| \approx 5|V|$). Ngoài ra, để đối chứng đầy đủ lý thuyết trên Slide 4, chương trình cũng khảo sát đồ thị dày lên tới mật độ $80\%$ ($N = 1.000$, $|E| = 399.694$).
- **Ràng buộc thời gian thực thi:** Thời gian tính MST cho đàn $1.000\text{–}5.000$ drone phải nhỏ hơn $50\text{ ms}$ (tốt hơn nhiều so với ngưỡng $1\text{ s}$ của trạm điều khiển). Việc dựng đồ thị lân cận từ tọa độ 3D sử dụng **3D Spatial Grid Hashing** kích thước ô $R_{\max}$ để tránh nút thắt cổ chai $O(N^2)$.
- **Ràng buộc bộ nhớ:** Biểu diễn đồ thị bằng **danh sách kề (Adjacency List)** tốn $O(|V| + |E|)$ thay vì ma trận kề $O(|V|^2)$ (với $N=10.000$, ma trận kề `double` cần ~800 MB RAM, trong khi danh sách kề chỉ cần vài MB). Binomial Heap chỉ lưu $N$ nút ($36$ byte/nút kể cả con trỏ `node_ptr` $\Rightarrow$ ~360 KB cho $10.000$ drone).
- **Điều kiện kỹ thuật của Binomial Heap (Slide 5):** Binomial Heap không hỗ trợ tìm kiếm (`SEARCH`) hiệu quả. Vì vậy khi cài đặt `DECREASE-KEY` trong Prim, hệ thống bắt buộc duy trì mảng ánh xạ con trỏ `node_ptr[v]` ($O(N)$ bộ nhớ) để truy cập trực tiếp nút chứa drone $v$ trong $O(1)$.

---

## 1.5. Ví dụ đầu vào, đầu ra và giải thích kết quả (Giải tay chi tiết)

Để minh họa chính xác cách thuật toán **Prim kết hợp Binomial Heap** vận hành theo đúng các Slide 3, 14, 22, 29 và 33, ta xét một đàn drone nhỏ gồm **$N = 6$ drone** ($D_0, D_1, D_2, D_3, D_4, D_5$), chọn **$D_0$ làm drone gốc**, bán kính phủ sóng $R_{\max} = 14{,}0\text{ m}$, và hàm trọng số Euclid $w(u,v) = d(u,v)$. *(Ví dụ này khớp hoàn toàn với kịch bản `example6` trong chương trình tại [`../results/example6_trace.json`](../results/example6_trace.json)).*

### a) Đầu vào: Tọa độ 3D và tập cạnh liên lạc khả dụng ($|V| = 6$, $|E| = 11$)

| Drone | $x$ (m) | $y$ (m) | $z$ (m) | Pin | Vai trò |
|:---:|:---:|:---:|:---:|:---:|---|
| $D_0$ | $0$ | $0$ | $10$ | $100\%$ | **Drone gốc (Root)** |
| $D_1$ | $6$ | $0$ | $10$ | $92\%$ | Drone thường |
| $D_2$ | $0$ | $8$ | $10$ | $85\%$ | Drone thường |
| $D_3$ | $6$ | $8$ | $10$ | $78\%$ | Drone thường |
| $D_4$ | $10$ | $4$ | $13$ | $65\%$ | Drone thường |
| $D_5$ | $3$ | $12$ | $14$ | $90\%$ | Drone thường |

Các cạnh hợp lệ có $d(u,v) \le 14{,}0\text{ m}$ (ghi nhận $\sqrt{41} \approx 6{,}4031$ và $\sqrt{114} \approx 10{,}6771$):
- $(D_0, D_1): 6{,}0000$ | $(D_0, D_2): 8{,}0000$ | $(D_0, D_3): 10{,}0000$
- $(D_1, D_2): 10{,}0000$ | $(D_1, D_3): 8{,}0000$ | $(D_1, D_4): 6{,}4031$
- $(D_2, D_3): 6{,}0000$ | $(D_2, D_5): 6{,}4031$
- $(D_3, D_4): 6{,}4031$ | $(D_3, D_5): 6{,}4031$ | $(D_4, D_5): 10{,}6771$

### b) Vết thực thi từng bước trên Binomial Heap $Q$

Ký hiệu cây nhị thức $B_k$ là một cây có gốc và các cây con từ trái sang phải; mỗi nút ghi `Di(key)`. Số lượng cây trong $Q$ luôn ứng đúng với biểu diễn nhị phân của $|Q|$ (Slide 14).

| Bước | Thao tác `EXTRACT-MIN` | Các lệnh `DECREASE-KEY` | $|Q|$ (nhị phân) | Cấu trúc Rừng Cây Nhị Thức $Q$ sau bước |
|:---:|---|---|:---:|---|
| **0** | *(Khởi tạo)* Chèn $D_0(0)$ và $D_1\text{–}D_5(\infty)$ | — | $6 = (110)_2$ | $B_1\bigl[D_4(\infty)\!\to\! D_5(\infty)\bigr] \;\rightarrow\; B_2\bigl[D_0(0)\!\to\! D_2(\infty)(D_3(\infty)),\, D_1(\infty)\bigr]$ |
| **1** | Rút **$D_0(0)$** ($\pi=\text{NIL}$); đảo con $[D_2,D_1]\!\to\![D_1,D_2]$ rồi `UNION` | $D_1\leftarrow 6{,}0$; $D_2\leftarrow 8{,}0$; $D_3\leftarrow 10{,}0$ | $5 = (101)_2$ | $B_0\bigl[D_1(6{,}0)\bigr] \;\rightarrow\; B_2\bigl[D_2(8{,}0)\!\to\! D_3(10{,}0)(D_4(\infty)),\, D_5(\infty)\bigr]$ |
| **2** | Rút **$D_1(6{,}0)$** ($\pi=D_0$); thêm cạnh $(D_0,D_1)$ | $D_3\leftarrow 8{,}0$; $D_4\leftarrow 6{,}4031$ *(nổi 2 mức lên gốc $B_2$!)* | $4 = (100)_2$ | $B_2\bigl[D_4(6{,}4031)\!\to\! D_2(8{,}0)(D_3(8{,}0)),\, D_5(\infty)\bigr]$ |
| **3** | Rút **$D_4(6{,}4031)$** ($\pi=D_1$); thêm cạnh $(D_1,D_4)$ | $D_3\leftarrow 6{,}4031$ *(đổi chỗ lên trên $D_2$!)*; $D_5\leftarrow 10{,}6771$ | $3 = (011)_2$ | $B_0\bigl[D_5(10{,}6771)\bigr] \;\rightarrow\; B_1\bigl[D_3(6{,}4031)\!\to\! D_2(8{,}0)\bigr]$ |
| **4** | Rút **$D_3(6{,}4031)$** ($\pi=D_4$); thêm cạnh $(D_4,D_3)$ | $D_2\leftarrow 6{,}0$; $D_5\leftarrow 6{,}4031$ | $2 = (010)_2$ | $B_1\bigl[D_2(6{,}0)\!\to\! D_5(6{,}4031)\bigr]$ |
| **5** | Rút **$D_2(6{,}0)$** ($\pi=D_3$); thêm cạnh $(D_3,D_2)$ | — | $1 = (001)_2$ | $B_0\bigl[D_5(6{,}4031)\bigr]$ |
| **6** | Rút **$D_5(6{,}4031)$** ($\pi=D_3$); thêm cạnh $(D_3,D_5)$ | — | $0$ | Rỗng (`head[Q] = NIL`) |

*Minh họa đặc biệt ở Bước 2:* Sau khi `EXTRACT-MIN` rút $D_1$, trong cây $B_2$ có đường dẫn từ lá lên gốc là $D_4(\infty) \to D_3(10{,}0) \to D_2(8{,}0)$. Khi xét cạnh $(D_1, D_4)$ có trọng số $6{,}4031$, thao tác `DECREASE-KEY` gán lại khóa $D_4$ và **nổi khóa lên 2 mức**, đồng thời đổi chỗ trường `value` (`drone_id`) và **cập nhật đồng bộ mảng `node_ptr`** tại mỗi lần hoán đổi (Slide 33 dòng 8). Nhờ vậy ở Bước 3, khi `DECREASE-KEY` cập nhật $D_3$, `node_ptr[3]` vẫn trỏ đúng tới nút đang chứa $D_3$!

### c) Đầu ra và kiểm chứng tính tối ưu

Cây khung kết quả gồm đúng $|V| - 1 = 5$ cạnh, xuất phát từ gốc $D_0$:

```text
D0 (Gốc, hop=0)
 └── (6.0000 m) ── D1 (hop=1)
                    └── (6.4031 m) ── D4 (hop=2)
                                       └── (6.4031 m) ── D3 (hop=3)
                                                          ├── (6.0000 m) ── D2 (hop=4)
                                                          └── (6.4031 m) ── D5 (hop=4)
```

- **Tổng trọng số tối ưu:** $W(T) = 6{,}0000 + 6{,}4031 + 6{,}4031 + 6{,}0000 + 6{,}4031 = \mathbf{31{,}2094\text{ m}}$.
- **Các chỉ số cây:** `max_hop_depth = 4`, `max_degree = 3` (tại $D_3$), `is_connected = true`.
- **Thống kê thao tác nội tại của Binomial Heap:** `inserts = 6`, `extract_mins = 6`, `decrease_keys = 9`, `unions = 10`, `links = 6`, `key_swaps = 5`, `comparisons = 27`, `max_root_list_len = 2` ($\le \lfloor \lg_2 6 \rfloor + 1 = 3$).
- **Kiểm chứng tính tối ưu (Cut Property):** Tại mỗi bước chọn cạnh an toàn, cạnh được thêm vào luôn có trọng số nhỏ nhất băng qua lát cắt $(S, V \setminus S)$ với $S$ là tập drone đã nằm trong cây MST. Do đó không tồn tại cây khung nào khác có tổng chiều dài nhỏ hơn $31{,}2094\text{ m}$ (đã đối chiếu khớp tuyệt đối với Kruskal trong `test_suite.cpp`).
