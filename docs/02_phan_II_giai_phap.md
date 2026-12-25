# PHẦN II. GIẢI PHÁP

## 2.1. Lý thuyết cơ bản về các cấu trúc dữ liệu và thuật toán sử dụng

### 2.1.1. Đống hợp nhất được và bảng so sánh độ phức tạp

Một **đống hợp nhất được** là cấu trúc dữ liệu hàng đợi ưu tiên hỗ trợ 5 thao tác cơ bản:
- `MAKE-HEAP()`: tạo và trả về một đống rỗng.
- `INSERT(H, x)`: chèn nút $x$ (đã có khóa) vào đống $H$.
- `MINIMUM(H)`: trả về con trỏ tới nút có khóa nhỏ nhất trong $H$.
- `EXTRACT-MIN(H)`: tách và trả về nút có khóa nhỏ nhất khỏi $H$.
- `UNION(H1, H2)`: hợp nhất tất cả các nút của hai đống $H_1, H_2$ thành một đống mới (đồng thời hủy hai đống ban đầu).

Để phục vụ các thuật toán đồ thị như Prim hay Dijkstra, đống nhị thức còn hỗ trợ thêm 2 thao tác:
- `DECREASE-KEY(H, x, k)`: giảm giá trị khóa của nút $x$ trong $H$ xuống giá trị mới $k \le \text{key}[x]$.
- `DELETE(H, x)`: xóa nút $x$ khỏi đống $H$.

Bảng 2.1 so sánh độ phức tạp thời gian của ba cấu trúc đống phổ biến (với $n$ là số phần tử trong đống):

| Thao tác | Đống nhị phân (trường hợp xấu nhất) | **Đống nhị thức (trường hợp xấu nhất)** | Đống Fibonacci (khấu hao) |
|---|:---:|:---:|:---:|
| `MAKE-HEAP` | $\Theta(1)$ | **$\Theta(1)$** | $\Theta(1)$ |
| `INSERT` | $\Theta(\lg n)$ | **$O(\lg n)$** | $\Theta(1)$ |
| `MINIMUM` | $\Theta(1)$ | **$O(\lg n)$** | $\Theta(1)$ |
| `EXTRACT-MIN` | $\Theta(\lg n)$ | **$\Theta(\lg n)$** | $O(\lg n)$ |
| `UNION` | $\Theta(n)$ | **$O(\lg n)$** | $\Theta(1)$ |
| `DECREASE-KEY` | $\Theta(\lg n)$ | **$\Theta(\lg n)$** | $\Theta(1)$ |
| `DELETE` | $\Theta(\lg n)$ | **$O(\lg n)$** | $O(\lg n)$ |

*Nhận xét:* Đống nhị thức không hỗ trợ thao tác tìm kiếm (`SEARCH`) nhanh một phần tử theo giá trị khóa, vì các nút chỉ tuân theo thứ tự cha nhỏ hơn con theo chiều dọc chứ không sắp xếp theo chiều ngang. Vì vậy, hai thao tác `DECREASE-KEY(H, x, k)` và `DELETE(H, x)` bắt buộc cần đầu vào là con trỏ $x$ trỏ trực tiếp đến nút cần xử lý.

---

### 2.1.2. Cây nhị thức $B_k$ và các tính chất cơ bản

**Định nghĩa:** Cây nhị thức bậc $k$, ký hiệu $B_k$ ($k = 0, 1, 2, \dots$), là một cây có thứ tự được định nghĩa quy nạp như sau:
- Cây $B_0$ chỉ gồm một nút duy nhất.
- Cây $B_k$ được tạo bằng cách liên kết hai cây $B_{k-1}$ lại với nhau: nút gốc của cây $B_{k-1}$ thứ nhất trở thành **nút con bên trái nhất** của nút gốc cây $B_{k-1}$ thứ hai.

```text
  B0       B1           B2                 B3
  ●        ●            ●                  ●
           │          ┌─┴─┐            ┌───┼───┐
           ●          ●   ●            ●   ●   ●
                      │              ┌─┴─┐ │
                      ●              ●   ● ●
                                     │
                                     ●
```

**Bổ đề (Bốn đặc tính của cây nhị thức $B_k$):** Với mọi số nguyên $k \ge 0$, cây nhị thức $B_k$ luôn thỏa mãn:
1. Có đúng $2^k$ nút.
2. Chiều cao của cây bằng $k$.
3. Tại độ sâu $i$ ($i = 0, 1, \dots, k$), có đúng $\binom{k}{i} = \frac{k!}{i!(k-i)!}$ nút.
4. Nút gốc có bậc bằng $k$ (lớn hơn bậc của mọi nút khác trong cây); nếu đánh số các con trực tiếp của gốc từ trái sang phải là $k-1, k-2, \dots, 0$ thì nút con thứ $i$ chính là gốc của một cây con $B_i$.

**Chứng minh đơn giản bằng quy nạp theo $k$:**
- **Bước cơ sở ($k = 0$):** Cây $B_0$ có $2^0 = 1$ nút, chiều cao bằng $0$, tại độ sâu $0$ có $\binom{0}{0} = 1$ nút, nút gốc có bậc $0$ và không có con. Bổ đề đúng với $k = 0$.
- **Bước quy nạp:** Giả sử cả 4 tính chất đều đúng với $B_{k-1}$. Vì $B_k$ được ghép từ hai cây $B_{k-1}$ bằng cách treo gốc cây trái xuống dưới gốc cây phải:
  1. *Số nút:* Tổng số nút bằng số nút của hai cây $B_{k-1}$ cộng lại: $2^{k-1} + 2^{k-1} = 2^k$.
  2. *Chiều cao:* Cây $B_{k-1}$ bên trái bị đẩy sâu thêm $1$ mức, nên chiều cao mới bằng $(k - 1) + 1 = k$.
  3. *Số nút ở độ sâu $i$:* Mọi nút ở độ sâu $i$ trong $B_k$ gồm các nút vốn ở độ sâu $i - 1$ của cây $B_{k-1}$ bên trái cộng với các nút ở độ sâu $i$ của cây $B_{k-1}$ bên phải. Theo giả thiết quy nạp và đẳng thức tổ hợp Pascal:
     $$D(k, i) = D(k-1, i-1) + D(k-1, i) = \binom{k-1}{i-1} + \binom{k-1}{i} = \binom{k}{i}$$
  4. *Bậc của gốc và các cây con:* Gốc cây phải vốn có $k - 1$ con theo thứ tự trái sang phải là $B_{k-2}, \dots, B_0$. Khi gắn thêm cây $B_{k-1}$ làm con trái nhất, bậc của gốc tăng lên thành $(k - 1) + 1 = k$, và danh sách con trực tiếp từ trái sang phải đúng là $B_{k-1}, B_{k-2}, \dots, B_0$.

Từ đó rút ra **Hệ quả:** Trong một cây nhị thức có $n$ nút, bậc lớn nhất của một nút bất kỳ (và chiều cao của cây) là $\lg_2 n$.

---

### 2.1.3. Đống nhị thức và cách biểu diễn dữ liệu

**Định nghĩa:** Một **đống nhị thức** $H$ là một tập hợp các cây nhị thức thỏa mãn hai điều kiện:
1. **Tính chất thứ tự đống (min-heap):** Trong mọi cây nhị thức của $H$, khóa của mỗi nút luôn lớn hơn hoặc bằng khóa của nút cha ($\text{key}[x] \ge \text{key}[p[x]]$). Do đó, gốc của mỗi cây chứa khóa nhỏ nhất trong cây đó.
2. **Duy nhất bậc:** Với mỗi bậc $k \ge 0$, trong $H$ có **nhiều nhất một** cây nhị thức $B_k$.

**Tính chất về số lượng cây:** Một đống nhị thức gồm $n$ nút có **nhiều nhất $\lfloor \lg_2 n \rfloor + 1$ cây nhị thức**. Thật vậy, mỗi số nguyên dương $n$ có một biểu diễn nhị phân duy nhất $n = \sum_{i=0}^{\lfloor \lg_2 n \rfloor} b_i 2^i$ với $b_i \in \{0, 1\}$. Do cây $B_i$ có đúng $2^i$ nút và mỗi bậc xuất hiện nhiều nhất một lần, cây $B_i$ có mặt trong $H$ khi và chỉ khi bit $b_i = 1$. Chẳng hạn, với $n = 10 = (1010)_2$, đống nhị thức gồm đúng 2 cây là $B_1$ (2 nút) và $B_3$ (8 nút).

**Biểu diễn *Con trái – Anh em phải*:**
Mỗi nút $x$ của đống nhị thức gồm các trường:
- `key[x]`: khóa ưu tiên (trọng số cạnh).
- `id[x]`: dữ liệu đi kèm (mã drone hoặc thông tin cạnh).
- `degree[x]`: bậc của nút (số con trực tiếp).
- `p[x]`: con trỏ tới nút cha (`NIL` nếu $x$ là gốc).
- `child[x]`: con trỏ tới nút con bên trái nhất của $x$ (`NIL` nếu $x$ là lá).
- `sibling[x]`: con trỏ tới nút anh em ngay bên phải của $x$ (`NIL` nếu là con phải nhất).

Các nút gốc của các cây nhị thức trong $H$ được nối thành một **danh sách liên kết đơn** bằng chính con trỏ `sibling`, bắt đầu từ con trỏ `head[H]`, và luôn được sắp xếp theo thứ tự **bậc `degree` tăng dần nghiêm ngặt**:

```text
head[H] ──► [Gốc B0] ──sibling──► [Gốc B2] ──sibling──► [Gốc B3] ──► NIL
                                     │ child
                                     ▼
                                 [Con B1] ──sibling──► [Con B0] ──► NIL
                                     │ child
                                     ▼
                                 [Con B0] ──► NIL
```

---

### 2.1.4. Cơ sở lý thuyết bài toán cây khung nhỏ nhất

Cho đồ thị vô hướng liên thông $G = (V, E, w)$ với trọng số cạnh dương. Giả sử $A$ là một tập con cạnh thuộc một cây khung nhỏ nhất nào đó của $G$. Chia tập đỉnh $V$ thành hai phần không rỗng $(S, V \setminus S)$ sao cho không có cạnh nào trong $A$ đi từ $S$ sang $V \setminus S$. Theo **tính chất lát cắt**, cạnh $(u, v) \in E$ có trọng số nhỏ nhất nối một đỉnh $u \in S$ với một đỉnh $v \in V \setminus S$ luôn là một cạnh an toàn để bổ sung vào $A$. Cả hai thuật toán Prim và hợp nhất nhiều đống cạnh dưới đây đều xây dựng cây khung nhỏ nhất dựa trực tiếp trên tính chất này.

---

## 2.2. Cấu trúc dữ liệu và thuật toán chính sử dụng giải quyết bài toán

### 2.2.1. Cài đặt các thao tác cốt lõi của đống nhị thức

Trong chương trình C++, mỗi thao tác được viết thành một hàm riêng, tên hàm dùng dấu gạch dưới thay cho dấu gạch nối (ví dụ `BINOMIAL_HEAP_UNION`). Mỗi nút được khai báo theo cấu trúc *con trái – anh em phải*, còn đống chỉ gồm con trỏ tới gốc đầu tiên:

```cpp
struct BinomialNode {
    double key;                        // Khoa uu tien (trong so canh)
    int id;                            // Ma drone hoac so thu tu canh
    int degree = 0;                    // Bac cua nut (so con truc tiep)
    BinomialNode* p = NIL;             // Con tro cha
    BinomialNode* child = NIL;         // Con tro con trai nhat
    BinomialNode* sibling = NIL;       // Con tro anh em ben phai
};

struct BinomialHeap {
    BinomialNode* head = NIL;          // head[H]: goc dau tien trong danh sach goc
};
```

Các thao tác trên đống nhị thức $H$ gồm:

1. **Tạo đống rỗng — `MAKE-BINOMIAL-HEAP()` ($\Theta(1)$):** Tạo và trả về đống rỗng $H$ với `head[H] = NIL`.

2. **Tìm phần tử nhỏ nhất — `BINOMIAL-HEAP-MINIMUM(H)` ($O(\lg n)$):**
   Duyệt dọc danh sách gốc bắt đầu từ `head[H]` theo con trỏ `sibling` để tìm gốc có khóa nhỏ nhất. Vì danh sách có tối đa $\lfloor \lg_2 n \rfloor + 1$ gốc, thao tác mất $O(\lg n)$.

3. **Liên kết hai cây cùng bậc — `BINOMIAL-LINK(y, z)` ($O(1)$):**
   Biến nút gốc $y$ của cây $B_{k-1}$ thành con trái nhất của nút gốc $z$ của cây $B_{k-1}$ (với `key[z] <= key[y]`) để tạo cây $B_k$:
   ```text
   p[y] ← z
   sibling[y] ← child[z]
   child[z] ← y
   degree[z] ← degree[z] + 1
   ```

4. **Trộn danh sách gốc — `BINOMIAL-HEAP-MERGE(H1, H2)` ($O(\lg n)$):**
   Trộn hai danh sách gốc đã tăng dần theo bậc của $H_1$ và $H_2$ thành một danh sách duy nhất có bậc không giảm (tương tự bước trộn trong sắp xếp trộn). Tổng số gốc của hai đống tối đa là $\lfloor \lg_2 n_1 \rfloor + \lfloor \lg_2 n_2 \rfloor + 2 = O(\lg n)$ nên thời gian trộn là $O(\lg n)$.

5. **Hợp nhất hai đống — `BINOMIAL-HEAP-UNION(H1, H2)` ($O(\lg n)$):**
   Đây là phép toán trọng tâm, tương tự phép cộng hai số nhị phân có nhớ. Sau khi gọi `BINOMIAL-HEAP-MERGE(H1, H2)`, danh sách gốc có thể xuất hiện 2 hoặc 3 cây liên tiếp cùng bậc. Ta dùng ba con trỏ `prev_x`, `x`, `next_x` đi một lượt từ trái sang phải để xử lý 4 trường hợp:
   - **Trường hợp 1 (`degree[x] != degree[next_x]`):** Hai cây kề nhau khác bậc, không cần gộp; tịnh tiến con trỏ sang phải (`prev_x ← x; x ← next_x`).
   - **Trường hợp 2 (ba cây liên tiếp cùng bậc: `degree[x] == degree[next_x] == degree[sibling[next_x]]`):** Giữ lại cây `x`, tịnh tiến sang phải để gộp hai cây sau ở lượt lặp kế tiếp (tương đương phép cộng nhị phân $1 + 1 + 1 = 1$ và nhớ $1$).
   - **Trường hợp 3 (hai cây cùng bậc và `key[x] <= key[next_x]`):** Gỡ `next_x` khỏi danh sách gốc và liên kết `BINOMIAL-LINK(next_x, x)` để `x` trở thành gốc cây $B_{k+1}$.
   - **Trường hợp 4 (hai cây cùng bậc và `key[x] > key[next_x]`):** Gỡ `x` khỏi danh sách gốc (cập nhật `head[H]` hoặc `sibling[prev_x]`), liên kết `BINOMIAL-LINK(x, next_x)` và chuyển `x ← next_x`.

   Do vòng lặp chạy tối đa $O(\lg n)$ lần và mỗi lần tốn $O(1)$, tổng thời gian chạy của `UNION` là **$O(\lg n)$**. Hàm `BINOMIAL_HEAP_UNION(H1, H2)` trong chương trình trả về một đống mới $H$; hai đống $H_1, H_2$ bị hủy (`head` của chúng được đặt về `NIL`) vì mọi nút đã chuyển sang $H$.

6. **Chèn một nút — `BINOMIAL-HEAP-INSERT(H, x)` ($O(\lg n)$):**
   Khởi tạo đống tạm $H'$ chỉ gồm một nút $x$ (bậc $0$), rồi gọi `H ← BINOMIAL-HEAP-UNION(H, H')`. Vì `UNION` duyệt hết danh sách gốc nên mỗi lần chèn tốn $O(\lg n)$.
   *Số phép liên kết khi chèn liên tiếp:* Chèn $n$ phần tử vào đống rỗng giống hệt việc tăng một bộ đếm nhị phân từ $0$ lên $n$. Mỗi phép `BINOMIAL-LINK` ứng với một lần cộng có nhớ làm lật một bit từ $1$ về $0$. Trong $n$ bước đếm, bit $0$ lật về $0$ nhiều nhất $\lfloor n/2 \rfloor$ lần, bit $1$ nhiều nhất $\lfloor n/4 \rfloor$ lần, bit $2$ nhiều nhất $\lfloor n/8 \rfloor$ lần,... Do đó tổng số phép liên kết sau $n$ lần chèn luôn nhỏ hơn:
   $$\frac{n}{2} + \frac{n}{4} + \frac{n}{8} + \dots < n$$
   Suy ra trung bình mỗi lần chèn thực hiện chưa tới **1 phép liên kết**, tức *số phép liên kết* có chi phí khấu hao $O(1)$. Tuy nhiên, *tổng chi phí* của `INSERT` vẫn là $O(\lg n)$, vì `BINOMIAL-HEAP-MERGE` và vòng lặp của `UNION` vẫn đi qua mọi gốc còn lại dù không cần liên kết thêm (trung bình khoảng $\frac{1}{2}\lg n$ gốc, xem Thí nghiệm 4). Muốn cả thao tác đạt khấu hao $O(1)$ thì phải viết `INSERT` riêng, dừng ngay khi hết nhớ thay vì gọi `UNION`; chương trình giữ đúng cách cài đặt chuẩn qua `UNION`.

7. **Tách phần tử nhỏ nhất — `BINOMIAL-HEAP-EXTRACT-MIN(H)` ($\Theta(\lg n)$):**
   Tìm và gỡ nút gốc `x` có khóa nhỏ nhất khỏi danh sách gốc của $H$. Vì các con của `x` có bậc **giảm dần** từ $k-1$ về $0$, ta đảo ngược danh sách con của `x` (đồng thời đặt `p[c] ← NIL` cho từng nút con) để tạo thành đống $H'$ có bậc **tăng dần** $0, 1, \dots, k-1$, rồi gọi `H ← BINOMIAL-HEAP-UNION(H, H')`. Cả bước tìm gốc nhỏ nhất, đảo danh sách con và hợp nhất đều tốn $O(\lg n)$.

8. **Giảm khóa — `BINOMIAL-HEAP-DECREASE-KEY(H, x, k)` ($\Theta(\lg n)$) và cơ chế đồng bộ `node_ptr`:**
   Gán `key[x] ← k`, sau đó lặp việc so sánh nút hiện tại `y` với cha `z = p[y]`; nếu `key[y] < key[z]` thì đổi chỗ hai nút để đưa khóa nhỏ lên trên (vì độ sâu tối đa của cây là $\lfloor \lg_2 n \rfloor$, vòng lặp chạy tối đa $\lfloor \lg_2 n \rfloor$ lần).
   *Điểm cài đặt quan trọng:* Khi đổi chỗ khóa `key[y] ↔ key[z]` và mã drone `id[y] ↔ id[z]`, chương trình **phải cập nhật đồng thời mảng ánh xạ vị trí**:
   ```cpp
   std::swap(y->key, z->key);      // doi khoa
   std::swap(y->id, z->id);        // doi thong tin phu
   node_ptr[y->id] = y;            // ghi lai vi tri moi
   node_ptr[z->id] = z;
   ```
   Nhờ đó, mọi lệnh giảm khóa về sau luôn tìm đúng địa chỉ nút chứa drone tương ứng chỉ trong $O(1)$.

9. **Xóa một nút — `BINOMIAL-HEAP-DELETE(H, x)` ($O(\lg n)$):**
   Thực hiện `BINOMIAL-HEAP-DECREASE-KEY(H, x, -∞)` để đẩy `x` lên gốc, sau đó gọi `BINOMIAL-HEAP-EXTRACT-MIN(H)`.

---

### 2.2.2. Thuật toán chính: Prim sử dụng đống nhị thức

Để dựng cây truyền dẫn từ một drone chỉ huy gốc $r$ phủ toàn bộ đàn drone $G = (V, E, w)$, thuật toán Prim duy trì một đống nhị thức $Q$ chứa các drone chưa đưa vào cây, với khóa `key[v]` là trọng số cạnh nhẹ nhất nối $v$ tới tập drone đã thuộc cây:

```text
DRONE-SWARM-MST-PRIM(G = (V, E, w), r)
 1  Q ← MAKE-BINOMIAL-HEAP()
 2  for mỗi drone v ∈ V do
 3      key[v] ← +∞;  π[v] ← NIL;  in_mst[v] ← false
 4  key[r] ← 0
 5  for mỗi drone v ∈ V do
 6      node_ptr[v] ← BINOMIAL-HEAP-INSERT(Q, key[v], v)
 7  while Q ≠ ∅ do
 8      (u_key, u) ← BINOMIAL-HEAP-EXTRACT-MIN(Q)
 9      in_mst[u] ← true
10      if u_key = +∞ then continue          // Bỏ qua nếu đỉnh thuộc thành phần rời rạc
11      for mỗi cạnh (u, v) ∈ Adj[u] do
12          if (not in_mst[v]) and (w(u, v) < key[v]) then
13              π[v] ← u
14              key[v] ← w(u, v)
15              BINOMIAL-HEAP-DECREASE-KEY(Q, node_ptr[v], w(u, v))
16  return π
```

**Phân tích độ phức tạp:**
- **Khởi tạo (dòng 1–6):** Thực hiện $|V|$ phép `INSERT`, mỗi phép $O(\lg|V|)$ $\Rightarrow$ tổng chi phí $O(|V|\lg|V|)$.
- **Vòng lặp chính (dòng 7–15):**
  - Thực hiện đúng $|V|$ phép `EXTRACT-MIN`, mỗi phép $O(\lg |V|)$ $\Rightarrow$ tổng chi phí **$O(|V|\lg |V|)$**.
  - Mỗi cạnh vô hướng $\{u, v\} \in E$ được kiểm tra tối đa 2 lần, dẫn tới số lần gọi `DECREASE-KEY` không vượt quá $|E|$. Mỗi lần giảm khóa tốn $O(\lg |V|)$ $\Rightarrow$ tổng chi phí **$O(|E|\lg |V|)$**.
- **Tổng độ phức tạp thời gian:**
  $$T(|V|, |E|) = O\bigl((|V| + |E|)\lg |V|\bigr)$$
  - Với đồ thị **đàn drone ba chiều thưa** ($|E| = O(|V|)$): thời gian chạy là **$O(|V|\lg |V|)$**.
  - Với đồ thị **dày** ($|E| = O(|V|^2)$): thời gian chạy là **$O(|V|^2 \lg |V|)$** (trong khi đống Fibonacci đạt $O(|E| + |V|\lg |V|) = O(|V|^2)$ nhờ `DECREASE-KEY` khấu hao $O(1)$).
- **Độ phức tạp không gian:** $O(|V| + |E|)$ để lưu danh sách kề của đồ thị và $O(|V|)$ để lưu các nút của đống nhị thức cùng các mảng `node_ptr`, `key`, `π`, `in_mst`.

---

### 2.2.3. Thuật toán hợp nhất nhiều đống nhị thức (`MST-MERGEABLE-HEAP`)

Bên cạnh thuật toán Prim mở rộng từ một gốc duy nhất, khi bài toán yêu cầu kết nối dần các drone hoặc hợp nhất nhiều nhóm drone cất cánh độc lập, ta có thể khai thác trực tiếp phép toán thế mạnh **`BINOMIAL-HEAP-UNION`** thông qua cấu trúc mảng các đống cạnh:

```cpp
struct TreeEdge { int u, v; double weight; };   // Canh noi drone u voi drone v

std::vector<BinomialHeap> E(n);   // E[i] = dong nhi thuc chua cac canh cua thanh phan i
std::vector<TreeEdge> edge;       // Dong chi luu so thu tu id; edge[id] la canh that
```

**Ý tưởng và mã giả thuật toán:**
Ban đầu, mỗi drone $v_i$ là một tập đỉnh riêng $V_i = \{v_i\}$ gắn với một đống nhị thức $E_i$ chứa toàn bộ các cạnh kề với $v_i$. Ở mỗi bước, khi vẫn còn hơn một tập đỉnh, ta chọn một tập $V_i$, rút cạnh nhẹ nhất $(u, v)$ ra khỏi $E_i$. Nếu $u \in V_i$ và $v \in V_j$ thuộc hai thành phần khác nhau ($i \neq j$), ta đưa cạnh $(u, v)$ vào cây khung kết quả, hợp nhất hai tập đỉnh $V_i \leftarrow V_i \cup V_j$, đồng thời **hợp nhất hai đống cạnh** bằng `BINOMIAL-HEAP-UNION(E_i, E_j)`:

```text
MST-MERGEABLE-HEAP(G = (V, E, w))
 1  T ← ∅
 2  for mỗi đỉnh v_i ∈ V do
 3      V_i ← {v_i}
 4      E_i ← MAKE-BINOMIAL-HEAP()
 5      for mỗi cạnh (v_i, v) ∈ Adj[v_i] do
 6          BINOMIAL-HEAP-INSERT(E_i, (v_i, v))
 7  while còn hơn một tập đỉnh V_i chưa nối hết do
 8      Chọn một tập đỉnh V_i khác rỗng
 9      (u, v) ← BINOMIAL-HEAP-EXTRACT-MIN(E_i)
10      Tìm tập V_i chứa u và tập V_j chứa v (dùng cấu trúc tập rời nhau DSU)
11      if i ≠ j then
12          T ← T ∪ {(u, v)}
13          V_i ← V_i ∪ V_j; hủy V_j
14          E_i ← BINOMIAL-HEAP-UNION(E_i, E_j)
15  return T
```

**Phân tích độ phức tạp:**
- Bước khởi tạo chèn $2|E|$ cạnh vào các đống nhị thức tốn tổng thời gian $O(|E|\lg |E|) = O(|E|\lg |V|)$.
- Trong vòng lặp `while`: mỗi cạnh trong $2|E|$ bản sao cạnh bị rút ra bởi `EXTRACT-MIN` tối đa 1 lần, tốn tổng cộng $O(|E|\lg |E|) = O(|E|\lg |V|)$. Phép kiểm tra và hợp nhất tập đỉnh bằng cấu trúc tập rời nhau (*Disjoint Set Union* với nén đường đi và hợp nhất theo hạng) tốn gần $O(1)$ mỗi lần.
- Phép hợp nhất hai đống cạnh thực hiện tối đa $|V| - 1$ lần:
  - Khi dùng **đống nhị thức**, mỗi lần `BINOMIAL-HEAP-UNION` chỉ tốn $O(\lg |E|)$, nên tổng chi phí hợp nhất là **$O(|V|\lg |V|)$** $\Rightarrow$ tổng độ phức tạp thuật toán là **$O(|E|\lg |V|)$**.
  - Khi dùng **đống nhị phân**, mỗi lần `UNION` phải xây dựng lại mảng đống trong $\Theta(|E_i| + |E_j|)$. Nếu chọn lặp lại một thành phần lớn dần để gộp từng cụm nhỏ vào (trường hợp xấu nhất), tổng chi phí hợp nhất tăng vọt lên **$\Theta(|V|\cdot|E|)$**. Tuy nhiên, nếu thứ tự chọn $V_i$ ở dòng 8 được điều phối theo hàng đợi vòng tròn (gộp cân bằng từng cặp thành phần qua $\lg |V|$ tầng), tổng chi phí xây lại đống nhị phân giảm về $O(|E|\lg |V|)$ — một đặc điểm quan trọng sẽ được kiểm chứng trực tiếp bằng thực nghiệm ở Phần III.
