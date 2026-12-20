# PHẦN II. GIẢI PHÁP

## 2.1. Lý thuyết cơ bản về các cấu trúc dữ liệu và thuật toán sử dụng

Phần này trình bày hệ thống lý thuyết bám sát bài giảng **`Slides/Lecture 9-BinomHeaps.ppt`** (Vuillemin 1978; CLRS Chương 19 & 23).

### 2.1.1. Đống hợp nhất được (Mergeable Heap ADT — Slides 1, 2, 5, 39)

Một **đống hợp nhất được** hỗ trợ 5 thao tác nền tảng (`MAKE-HEAP`, `INSERT`, `MINIMUM`, `EXTRACT-MIN`, `UNION`) và 2 thao tác mở rộng phục vụ thuật toán đồ thị (`DECREASE-KEY`, `DELETE`). Bảng dưới đây tổng hợp độ phức tạp tiệm cận giữa ba cấu trúc Heap quan trọng:

| Thao tác | Binary Heap (worst-case) | **Binomial Heap (worst-case)** | Fibonacci Heap (amortized) |
|---|:---:|:---:|:---:|
| `MAKE-HEAP()` | $\Theta(1)$ | **$\Theta(1)$** | $\Theta(1)$ |
| `INSERT(H, x)` | $\Theta(\lg n)$ | **$O(\lg n)$** *(khấu hao $O(1)$)* | $\Theta(1)$ |
| `MINIMUM(H)` | $\Theta(1)$ | **$O(\lg n)$** *(bản cache: $O(1)$)* | $\Theta(1)$ |
| `EXTRACT-MIN(H)` | $\Theta(\lg n)$ | **$\Theta(\lg n)$** | $O(\lg n)$ |
| `UNION(H1, H2)` | $\Theta(n)$ | **$O(\lg n)$** | $\Theta(1)$ |
| `DECREASE-KEY(H, x, k)` | $\Theta(\lg n)$ | **$\Theta(\lg n)$** | $\Theta(1)$ |
| `DELETE(H, x)` | $\Theta(\lg n)$ | **$\Theta(\lg n)$** | $O(\lg n)$ |

*Nhận xét quan trọng (Slide 5):* Binomial Heap **không hỗ trợ thao tác `SEARCH` hiệu quả**, vì các khóa chỉ được sắp thứ tự cục bộ theo tính chất đống (cha $\le$ con), không có trật tự toàn cục theo chiều ngang. Do đó `DECREASE-KEY(H, x, k)` và `DELETE(H, x)` bắt buộc nhận đầu vào là con trỏ `x` trỏ trực tiếp tới nút cần xử lý.

### 2.1.2. Cây nhị thức $B_k$ và các tính chất (Slides 6–12)

**Định nghĩa đệ quy (Slide 6):** Cây nhị thức $B_k$ ($k \ge 0$) là một cây có thứ tự được định nghĩa:
- $B_0$ gồm **một nút duy nhất**.
- $B_k$ gồm **hai cây nhị thức $B_{k-1}$** được liên kết sao cho nút gốc của cây thứ nhất trở thành **nút con bên trái nhất** của nút gốc cây thứ hai.

**Bổ đề (Đặc tính của $B_k$ — Slide 8):** Cây nhị thức $B_k$ thỏa mãn đồng thời 4 tính chất:
1. Có đúng $2^k$ nút.
2. Chiều cao của cây bằng $k$.
3. Có đúng $\binom{k}{i} = \frac{k!}{i!(k-i)!}$ nút tại độ sâu $i$, với mọi $i = 0, 1, \dots, k$.
4. Nút gốc có bậc $k$ (lớn hơn bậc của mọi nút khác trong cây); nếu đánh số các con trực tiếp của gốc từ trái sang phải là $k-1, k-2, \dots, 0$, thì con thứ $i$ là gốc của cây con $B_i$.

**Chứng minh (Quy nạp theo $k$ — Slides 9–11):**
- *Cơ sở ($k = 0$):* $B_0$ có $2^0 = 1$ nút, chiều cao $0$, tại độ sâu $0$ có $\binom{0}{0} = 1$ nút, gốc có bậc $0$ và không có con. Bổ đề đúng.
- *Giả thiết quy nạp:* Giả sử bổ đề đúng với $B_{k-1}$. Xét $B_k$ được tạo bằng cách gắn gốc của một cây $B_{k-1}$ làm con trái nhất của gốc cây $B_{k-1}$ kia:
  1. Tổng số nút của $B_k$ là $2^{k-1} + 2^{k-1} = 2^k$.
  2. Độ sâu lớn nhất tăng thêm 1 do cây con trái bị đẩy xuống 1 mức: $(k-1) + 1 = k$.
  3. Số nút ở độ sâu $i$ của $B_k$ bằng số nút ở độ sâu $i-1$ của cây $B_{k-1}$ bên trái cộng số nút ở độ sâu $i$ của cây $B_{k-1}$ bên phải:
     $$D(k, i) = D(k-1, i-1) + D(k-1, i) = \binom{k-1}{i-1} + \binom{k-1}{i} = \binom{k}{i}$$
  4. Gốc mới có thêm 1 con trái nhất là gốc của $B_{k-1}$, do đó bậc mới là $(k-1) + 1 = k$. Các con còn lại giữ nguyên từ trái sang phải là $B_{k-2}, \dots, B_0$. $\square$

**Hệ quả (Slide 12):** Trong một cây hoặc đống nhị thức gồm $n$ nút, bậc tối đa của mọi nút (và chiều cao tối đa của mọi cây) là **$\lfloor \lg_2 n \rfloor$**.

### 2.1.3. Đống nhị thức $H$ và biểu diễn LCRS (Slides 13–17)

**Định nghĩa (Slide 13):** Một **đống nhị thức (*Binomial Heap*)** $H$ là tập hợp các cây nhị thức thỏa mãn hai bất biến:
1. **Min-heap-ordered:** Mọi cây nhị thức trong $H$ thỏa mãn khóa của mỗi nút lớn hơn hoặc bằng khóa của nút cha ($\text{key}[x] \ge \text{key}[p[x]]$). Do đó gốc mỗi cây chứa khóa nhỏ nhất trong cây đó.
2. **Duy nhất bậc:** Với mỗi số nguyên $k \ge 0$, có **nhiều nhất một** cây nhị thức trong $H$ có gốc bậc $k$.

**Mối liên hệ nhị phân (Slide 14):** Vì $n$ có biểu diễn nhị phân duy nhất $n = \sum_{i=0}^{\lfloor \lg n \rfloor} b_i 2^i$ ($b_i \in \{0, 1\}$), cây $B_i$ xuất hiện trong $H$ khi và chỉ khi bit $b_i = 1$. Do đó $H$ chứa **tối đa $\lfloor \lg_2 n \rfloor + 1$ cây nhị thức**.

**Biểu diễn Con trái – Anh em phải (Left-Child, Right-Sibling — Slides 15–17):**
Mỗi nút `BinomialNode` trong mã nguồn [`source/cpp/core/binomial_heap.hpp`](../source/cpp/core/binomial_heap.hpp) lưu trữ đúng các trường theo slide:

```cpp
template <typename T>
struct BinomialNode {
    double key;                // Khoa uu tien (trong so canh w)
    T value;                   // Du lieu phu: drone_id hoac canh (u, v)
    int degree;                // Bac cua nut (so con truc tiep)
    BinomialNode<T>* p;        // Con tro cha p[x]
    BinomialNode<T>* child;    // Con tro con trai nhat child[x]
    BinomialNode<T>* sibling;  // Con tro anh em ke ben phai sibling[x]
};
```

Danh sách các nút gốc của $H$ được nối thành **danh sách liên kết đơn** qua con trỏ `sibling`, bắt đầu từ `head[H]`, sắp xếp **tăng dần nghiêm ngặt theo `degree`**.

### 2.1.4. Cơ sở lý thuyết Cây khung nhỏ nhất (MST) & Tính chất lát cắt

Cho đồ thị vô hướng liên thông $G = (V, E, w)$ có trọng số cạnh dương. Một tập cạnh con $A$ của một MST nào đó luôn có thể mở rộng an toàn bằng **cạnh nhẹ nhất băng qua lát cắt (*Cut Property*)**: nếu $(S, V \setminus S)$ là một phân hoạch của $V$ tôn trọng $A$ (không cạnh nào của $A$ băng qua lát cắt), thì cạnh nhẹ nhất $(u, v) \in E$ nối một đỉnh $u \in S$ với một đỉnh $v \in V \setminus S$ là **an toàn** để bổ sung vào $A$. Thuật toán Prim xây dựng tập $S$ mở rộng dần bắt đầu từ duy nhất 1 đỉnh gốc $r$.

---

## 2.2. Cấu trúc dữ liệu và thuật toán chính sử dụng giải quyết bài toán

### 2.2.1. Cài đặt 7 thao tác cốt lõi của Binomial Heap (Slides 18–35)

1. **`MAKE-BINOMIAL-HEAP()` — $\Theta(1)$ (Slide 18):** Khởi tạo `head[H] = NIL`, `size = 0`.
2. **`BINOMIAL-HEAP-MINIMUM(H)` — $O(\lg n)$ (Slide 19):** Duyệt qua danh sách gốc `head[H]` bằng con trỏ `sibling` tìm nút có `key` nhỏ nhất. Vì số gốc tối đa là $\lfloor \lg_2 n \rfloor + 1$, thời gian chạy là $O(\lg n)$. *(Ở biến thể cải tiến `MinCachedBinomialHeap`, ta lưu thêm con trỏ `min_cache_` để giảm thao tác này xuống **$O(1)$**).*
3. **`BINOMIAL-LINK(y, z)` — $O(1)$ (Slide 20):** Gắn gốc cây $B_{k-1}$ tại `y` làm con trái nhất của gốc cây $B_{k-1}$ tại `z` (với `key[z] <= key[y]`):
   `p[y] = z; sibling[y] = child[z]; child[z] = y; degree[z]++`.
4. **`BINOMIAL-HEAP-MERGE(H1, H2)` — $O(\lg n)$ (Slide 21):** Trộn hai danh sách gốc đã sắp tăng theo `degree` tương tự bước trộn của Merge Sort.
5. **`BINOMIAL-HEAP-UNION(H1, H2)` — $O(\lg n)$ (Slides 22–27):**
   Gọi `head[H] = BINOMIAL-HEAP-MERGE(H1, H2)`, sau đó dùng 3 con trỏ `prev-x`, `x`, `next-x` duyệt một lượt danh sách gốc và xử lý chính xác **4 trường hợp** (Slide 22):
   - **Case 1:** `degree[x] != degree[next-x]` $\Rightarrow$ tiến con trỏ (`prev-x = x; x = next-x`).
   - **Case 2:** Có **3 cây liên tiếp cùng bậc** (`degree[x] == degree[next-x] == degree[sibling[next-x]]`) $\Rightarrow$ bỏ qua liên kết ở vị trí `x`, tiến con trỏ để giữ lại `x` và liên kết hai cây sau ở vòng lặp kế tiếp.
   - **Case 3:** `degree[x] == degree[next-x]` và `key[x] <= key[next-x]` $\Rightarrow$ loại `next-x` khỏi danh sách gốc và gọi `BINOMIAL-LINK(next-x, x)`.
   - **Case 4:** `degree[x] == degree[next-x]` và `key[x] > key[next-x]` $\Rightarrow$ loại `x` khỏi danh sách gốc (cập nhật `head[H]` hoặc `sibling[prev-x]`), gọi `BINOMIAL-LINK(x, next-x)` và đặt `x = next-x`.

   Vì số gốc ngay sau `MERGE` tối đa là $\lfloor \lg n_1 \rfloor + \lfloor \lg n_2 \rfloor + 2 = O(\lg n)$ và mỗi vòng lặp thực hiện $O(1)$, tổng thời gian chạy là **$O(\lg n)$**.

6. **`BINOMIAL-HEAP-INSERT(H, x)` — $O(\lg n)$ worst-case, $O(1)$ khấu hao (Slide 28):**
   Tạo đống đơn nút $H'$ chứa $x$ rồi gọi `UNION(H, H')`.
   - *Phân tích khấu hao (bổ sung bậc Thạc sĩ):* Quá trình chèn liên tiếp $n$ phần tử vào đống rỗng tương đương hoàn toàn với việc **tăng một bộ đếm nhị phân từ $0$ lên $n$**. Mỗi phép `BINOMIAL-LINK` ứng với một lần cộng có nhớ (*bit flip $1 \to 0$*). Trong $n$ phép chèn, bit thứ $i$ chỉ chuyển từ $1 \to 0$ tối đa $\lfloor n / 2^{i+1} \rfloor$ lần. Do đó tổng số phép `LINK` bị chặn chặt bởi:
     $$\sum_{i=0}^{\lfloor \lg n \rfloor} \left\lfloor \frac{n}{2^{i+1}} \right\rfloor < n \sum_{i=1}^{\infty} \frac{1}{2^i} = n$$
     Suy ra chi phí khấu hao trung bình cho mỗi lần `INSERT` là **$O(1)$** (và sẽ được kiểm chứng trực tiếp ở Thí nghiệm 4A: `avg_links_per_insert → 1,0000`!).

7. **`BINOMIAL-HEAP-EXTRACT-MIN(H)` — $\Theta(\lg n)$ (Slides 29–31):**
   Tìm và tháo gốc `min_node` có khóa nhỏ nhất khỏi danh sách gốc của $H$. Do các con của `min_node` có bậc **giảm dần** $k-1, k-2, \dots, 0$ (Bổ đề tính chất 4), ta **đảo ngược danh sách con** (đồng thời đặt `p[c] = NIL` cho mọi con để tránh con trỏ treo) tạo thành đống $H'$ có bậc tăng dần $0, 1, \dots, k-1$, rồi gọi `UNION(H, H')`.
   - *Lưu ý cài đặt tinh tế đã được unit test phát hiện:* Trong biến thể `MinCachedBinomialHeap`, nếu `min_node` là cây duy nhất trong $H$ thì trước khi `UNION` danh sách `head_` tạm thời bằng `nullptr`, do đó cần tính lại `min_cache_` cho $H'$ ngay khi chuyển giao quyền sở hữu.

8. **`BINOMIAL-HEAP-DECREASE-KEY(H, x, k)` — $\Theta(\lg n)$ (Slides 32–34) & Cơ chế `node_ptr[v]`:**
   Gán `key[x] = k`, sau đó nổi dần khóa lên cha `z = p[y]` chừng nào `z != NIL && key[y] < key[z]`.
   - **Điểm kỹ thuật then chốt:** Ở mỗi bước đổi chỗ `key[y] <-> key[z]` **và** dữ liệu phụ `value[y] <-> value[z]` (chứa `drone_id`), mã nguồn **bắt buộc cập nhật đồng bộ mảng ánh xạ con trỏ**:
     ```cpp
     std::swap(y->key, z->key);
     std::swap(y->value, z->value);
     pos_map_.set(y->value, y);   // node_ptr[y.drone_id] = y
     pos_map_.set(z->value, z);   // node_ptr[z.drone_id] = z
     ```
     Nếu bỏ qua bước này, các lần `DECREASE-KEY` tiếp theo sẽ trỏ sai nút và phá vỡ hoàn toàn tính đúng đắn của thuật toán Prim!

9. **`BINOMIAL-HEAP-DELETE(H, x)` — $O(\lg n)$ (Slide 35):** Gọi `DECREASE-KEY(H, x, -∞)` rồi gọi `EXTRACT-MIN(H)`.

---

### 2.2.2. Thuật toán chính: `DRONE-SWARM-MST-PRIM` (Bám sát Slides 3–4, 36)

*Lưu ý hiệu đính học thuật:* Ở dòng 10 trên Slide 3 có lỗi đánh máy nhỏ ($\pi[v] \leftarrow w(u,v)$); trong mã giả chuẩn (CLRS) và cài đặt C++ thực tế, đỉnh cha phải được gán là **$\pi[v] \leftarrow u$**.

```text
DRONE-SWARM-MST-PRIM(G = (V, E, w), r)
 1  Q ← MAKE-BINOMIAL-HEAP()
 2  for each drone v ∈ V do
 3      key[v] ← +∞;  π[v] ← NIL;  in_mst[v] ← false
 4  key[r] ← 0
 5  for each drone v ∈ V do
 6      node_ptr[v] ← BINOMIAL-HEAP-INSERT(Q, key[v], v)
 7  while Q ≠ ∅ do
 8      (u_key, u) ← BINOMIAL-HEAP-EXTRACT-MIN(Q)
 9      in_mst[u] ← true
10      if u_key = +∞ then continue          // Xử lý an toàn nếu đồ thị mất liên thông
11      for each (u, v) ∈ Adj[u] do
12          if not in_mst[v] and w(u, v) < key[v] then
13              π[v] ← u
14              key[v] ← w(u, v)
15              BINOMIAL-HEAP-DECREASE-KEY(Q, node_ptr[v], w(u, v))
16  return π
```

**Phân tích độ phức tạp (khớp Slide 4):**
- **Khởi tạo (dòng 1–6):** $|V|$ phép `INSERT` $\Rightarrow$ $O(|V|)$ thời gian khấu hao (cận worst-case $O(|V|\lg|V|)$).
- **Vòng lặp chính (dòng 7–15):**
  - Thực hiện đúng $|V|$ lần `EXTRACT-MIN` $\Rightarrow$ tổng chi phí **$O(|V|\lg|V|)$**.
  - Mỗi cạnh vô hướng $\{u, v\} \in E$ được duyệt tối đa 2 lần (mỗi đầu mút 1 lần), do đó số lần gọi `DECREASE-KEY` bị chặn trên bởi $|E|$ (thực tế còn ít hơn đáng kể). Mỗi lần `DECREASE-KEY` tốn $O(\lg|V|)$ $\Rightarrow$ tổng chi phí **$O(|E|\lg|V|)$**.
- **Tổng thời gian chạy:**
  $$T(V, E) = O\bigl((|V| + |E|)\lg|V|\bigr)$$
  - Trường hợp mạng **đàn drone 3D thưa** ($|E| = O(|V|)$): **$T = O(|V|\lg|V|)$**.
  - Trường hợp đồ thị **dày** ($|E| = O(|V|^2)$): **$T = O(|V|^2\lg|V|)$** (trong khi Fibonacci Heap đạt $O(|E| + |V|\lg|V|) = O(|V|^2)$).
- **Độ phức tạp không gian:** $O(|V| + |E|)$ cho danh sách kề + $O(|V|)$ cho Binomial Heap, `node_ptr`, `key`, `π`, `in_mst`.

---

### 2.2.3. Thuật toán mở rộng: `MST-MERGEABLE-HEAP` (Bám sát Slides 37–38)

Ngoài Prim từ 1 drone gốc, Slide 37–38 của bài giảng còn đề xuất trực tiếp thuật toán tìm MST dựa trên **mảng các đống nhị thức cạnh** `BinomialEdge* E[N]`: mỗi thành phần liên thông $V_i$ sở hữu một Binomial Heap $E_i$ lưu các cạnh biên xuất phát từ $V_i$. Ở mỗi bước, ta rút cạnh nhỏ nhất `(u, v)` từ $E_i$; nếu $u$ và $v$ thuộc hai thành phần khác nhau (kiểm tra bằng **Disjoint Set Union — DSU** với path compression & union by rank trong gần $O(1)$ khấu hao), ta thêm cạnh vào cây khung và hợp nhất hai đống cạnh bằng **`E[new_root] = BINOMIAL-HEAP-UNION(E[i], E[j])`** trong **$O(\lg |E|)$** — nhanh vượt trội so với $\Theta(|E|)$ khi phải hợp nhất trên Binary Heap!

Cài đặt đầy đủ cả hai phiên bản (`mst_mergeable_binomial_heap` và `mst_mergeable_binary_heap`) được đặt trong [`source/cpp/algorithms/mst_algorithms.hpp`](../source/cpp/algorithms/mst_algorithms.hpp), tạo thành cầu nối hoàn hảo sang thí nghiệm hợp nhất đa tiểu đội drone ở Phần III và Phần IV.
