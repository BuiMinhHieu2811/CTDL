# PHẦN I. BÀI TOÁN

## 1.1. Bối cảnh và động cơ

Trong các lễ hội lớn, sự kiện thể thao hay chương trình nghệ thuật hiện đại, trình diễn ánh sáng bằng đàn drone ngày càng trở nên phổ biến nhờ khả năng tạo hình linh hoạt trên bầu trời. Một màn trình diễn thực tế thường huy động từ vài trăm đến hàng nghìn drone bay đồng thời trong không gian ba chiều, xếp thành các khối hình cầu, vòng xoắn ốc, chữ nổi hoặc biểu tượng chuyển động liên tục theo kịch bản. Ở những chương trình quy mô lớn, toàn bộ đàn bay thường được chia thành nhiều nhóm nhỏ cất cánh từ các bãi đáp khác nhau rồi bay hội tụ trên không trung để ghép thành một đội hình thống nhất.

Để toàn bộ các drone bay đúng quỹ đạo, đổi màu đèn đồng bộ và kịp thời nhận lệnh xử lý sự cố, hệ thống cần duy trì một mạng truyền thông vô tuyến ổn định kết nối toàn bộ các drone với nhau và với drone chỉ huy gốc (đóng vai trò cầu nối trực tiếp tới trạm điều khiển mặt đất). Nếu xét về cách tổ chức đường truyền, có hai phương án chính:

1. **Truyền trực tiếp hình sao (một điểm phát tới tất cả):** Drone chỉ huy gốc phát sóng trực tiếp tới mọi drone trong đàn. Tuy nhiên, trong truyền sóng không dây, công suất phát cần thiết tăng nhanh theo bình phương khoảng cách ($P \propto d^2$). Khi đội hình trải rộng hàng trăm mét trên không, các liên kết tầm xa tiêu tốn rất nhiều pin, dễ gây nhiễu sóng lẫn nhau và nhanh chóng làm cạn nguồn của drone gốc.
2. **Truyền tiếp sức theo cấu trúc cây khung:** Xuất phát từ một drone gốc (hoặc ghép nối dần từ các nhóm drone nhỏ), tín hiệu điều khiển được chuyển tiếp qua các drone lân cận gần nhau nhất sao cho mọi drone đều nhận được lệnh theo đúng một đường truyền duy nhất, không tạo thành vòng lặp gây nhiễu nghẽn mạng.

Yêu cầu đặt ra là tìm một cấu trúc cây liên kết phủ toàn bộ các drone trong đàn sao cho **tổng chi phí khoảng cách hoặc năng lượng truyền thông là nhỏ nhất**. Đây chính là bài toán **cây khung nhỏ nhất (MST)** trên đồ thị vô hướng có trọng số trong không gian ba chiều.

**Ý nghĩa thực tiễn của bài toán:**
- **Tiết kiệm năng lượng và hạn chế nhiễu sóng:** Giảm tổng độ dài liên kết giúp mỗi drone chỉ cần phát sóng ở công suất nhỏ tới láng giềng gần nhất, hạn chế nhiễu chéo kênh và kéo dài thời gian bay của cả màn trình diễn.
- **Đáp ứng tốc độ tính toán gần thời gian thực:** Khi các đàn drone liên tục chuyển đổi đội hình hoặc ghép nối nhiều nhóm bay với nhau, cây truyền dẫn cần được tính toán lại trong khoảng thời gian cỡ vài đến vài chục mili-giây. Việc ứng dụng cấu trúc **đống nhị thức** giúp thuật toán Prim đạt độ phức tạp $O(|V|\lg|V|)$ trên mạng drone thưa, đồng thời hỗ trợ phép hợp nhất nhiều hàng đợi cạnh trong thời gian $O(\lg n)$, rất phù hợp khi cần ghép nối nhiều nhóm drone độc lập.

---

## 1.2. Phát biểu bài toán

Bài toán bao quát hai tình huống thực tế của một lễ trình diễn drone: (1) thiết lập cây truyền dẫn tối ưu xuất phát từ một drone chỉ huy gốc phủ toàn bộ đàn, và (2) liên kết, hợp nhất các nhóm drone cất cánh riêng lẻ thành một mạng thống nhất có tổng chi phí nhỏ nhất.

### Đầu vào
- Tập hợp $N$ drone $V = \{v_0, v_1, \dots, v_{N-1}\}$, trong đó mỗi drone $v_i$ có các thuộc tính:
  - Tọa độ ba chiều tại thời điểm xét: $p_i = (x_i, y_i, z_i) \in \mathbb{R}^3$ (đơn vị: mét).
  - Tỉ lệ dung lượng pin còn lại: $b_i \in (0, 1]$ (trong mô phỏng lấy từ $25\%$ đến $100\%$).
  - Chỉ số nhóm (tiểu đội): $c_i \in \{0, 1, \dots, K-1\}$ dùng trong kịch bản nhiều nhóm drone bay hội tụ.
- Một **drone chỉ huy gốc** $r \in V$ (mặc định chọn $r = v_0$).
- Bán kính truyền sóng vô tuyến tối đa $R_{\max} > 0$. Từ tọa độ các drone và bán kính $R_{\max}$, ta dựng đồ thị vô hướng có trọng số $G = (V, E, w)$ với tập cạnh khả dụng:
  $$E = \bigl\{\{u, v\} \subseteq V \mid u \neq v \text{ và } 0 < d(u, v) \le R_{\max}\bigr\}$$
  trong đó $d(u, v) = \sqrt{(x_u - x_v)^2 + (y_u - y_v)^2 + (z_u - z_v)^2}$ là khoảng cách Euclid trong không gian ba chiều.
- Hàm trọng số cạnh dương $w: E \to \mathbb{R}^+$, hỗ trợ ba chế độ tính chi phí:
  1. **Khoảng cách Euclid:** $w(u, v) = d(u, v)$, giúp tối ưu tổng chiều dài đường truyền và dễ kiểm chứng trực tiếp bằng tay.
  2. **Suy hao sóng không gian tự do:** $w(u, v) = d(u, v)^2$, phản ánh năng lượng phát sóng tỉ lệ thuận với bình phương khoảng cách.
  3. **Trọng số kết hợp khoảng cách và dung lượng pin:**
     $$w(u, v) = \alpha \left(\frac{d(u, v)}{R_{\max}}\right)^2 \cdot 100 + \beta \left(\frac{1}{\max(b_u,\, 0{,}15)} + \frac{1}{\max(b_v,\, 0{,}15)}\right) \cdot 10$$
     với trọng số $\alpha = 0{,}7$, $\beta = 0{,}3$ (ngưỡng sàn $0{,}15$ tránh việc chi phí tăng quá đột ngột khi pin gần cạn).

### Đầu ra
- Một **cây khung nhỏ nhất** có gốc tại $r$: $T = (V, E_T)$ với $E_T \subseteq E$, gồm đúng $|V| - 1$ cạnh, liên thông và không chứa chu trình, được lưu qua mảng đỉnh cha $\pi[v]$ ($\pi[r] = \text{NIL}$, $\pi[v] = u$ nếu cạnh $(u, v) \in E_T$ dẫn từ hướng gốc $r$ tới $v$), sao cho tổng trọng số nhỏ nhất:
  $$W(T) = \sum_{(u, v) \in E_T} w(u, v) \longrightarrow \min$$
- Các thông số đánh giá chất lượng mạng truyền dẫn đi kèm:
  - Tổng trọng số $W(T)$ và tổng chiều dài vật lý của các liên kết $\sum_{(u,v)\in E_T} d(u,v)$ (mét).
  - Chiều sâu lớn nhất của cây (số chặng chuyển tiếp tối đa từ drone gốc tới một drone lá).
  - Bậc lớn nhất của một nút (số kết nối tối đa mà một drone phải duy trì đồng thời).
  - Tình trạng liên thông và số drone kết nối được tới gốc. Nếu đồ thị bị chia cắt do bán kính sóng quá nhỏ, thuật toán Prim trả về cây khung nhỏ nhất của thành phần chứa drone gốc và thống kê các drone bị cô lập; còn thuật toán hợp nhất đống cạnh trả về rừng khung nhỏ nhất của toàn bộ các nhóm.

---

## 1.3. Các giả định

Để bài toán được mô hình hóa chặt chẽ và phù hợp với phạm vi nghiên cứu về cấu trúc dữ liệu – thuật toán, báo cáo đặt ra các giả định sau:

1. **Mô hình ảnh chụp tĩnh tại từng mốc đội hình:** Tại mỗi thời điểm cần dựng cây liên kết cho một đội hình cụ thể, tọa độ các drone được xem là cố định trong suốt thời gian chạy thuật toán (thực tế chỉ kéo dài vài mili-giây, rất nhỏ so với chu kỳ thay đổi đội hình).
2. **Liên kết vô tuyến hai chiều đối xứng:** Các drone dùng cùng loại bộ thu phát nên tầm phủ sóng giữa $u$ và $v$ là như nhau theo cả hai chiều, do đó đồ thị $G$ là đồ thị vô hướng.
3. **Không gian bay thông thoáng:** Lễ trình diễn diễn ra trên bầu trời mở, không có vật cản lớn che chắn đường truyền giữa hai drone nằm trong bán kính $R_{\max}$.
4. **Trọng số cạnh dương và các drone không trùng vị trí:** Mọi cặp drone phân biệt đều có $d(u, v) > 0$ và $w(u, v) > 0$.
5. **Điều kiện dựng đồ thị trong mô phỏng quy mô lớn:** Khi một vùng quá đông đúc có số láng giềng vượt quá giới hạn kênh kết nối đồng thời của thiết bị, mô phỏng giới hạn số cạnh cục bộ giữ lại ở mỗi nút (tối đa 20–24 láng giềng gần nhất); ngược lại, nếu các cụm tách quá xa tầm sóng $R_{\max}$ trong kịch bản đánh giá quy mô, hệ thống tự động bổ sung cạnh cầu ngắn nhất giữa các cụm để đảm bảo đồ thị liên thông trước khi đo hiệu năng.

---

## 1.4. Ràng buộc và điều kiện

- **Quy mô dữ liệu:** Chương trình phải xử lý linh hoạt từ các ví dụ nhỏ ($N = 6$ drone) phục vụ theo dõi trực quan từng bước, cho tới các đàn trình diễn quy mô lớn ($N = 100$ đến $N = 10.000$ drone).
- **Tính thưa tự nhiên của mạng drone ba chiều:** Trong thực tế, hai drone luôn phải giữ khoảng cách an toàn tối thiểu $d_{\min} > 0$ để tránh va chạm cánh quạt, đồng thời tầm phát sóng $R_{\max}$ là hữu hạn. Do đó, số lượng drone lân cận nằm trong hình cầu bán kính $R_{\max}$ quanh mỗi drone bị chặn bởi một hằng số, dẫn tới đồ thị thực tế có tính thưa với $|E| = O(|V|)$ (trong thử nghiệm đội hình cầu, trung bình $|E| \approx 5|V|$). Bên cạnh đó, để đánh giá đầy đủ hiệu năng theo lý thuyết, chương trình vẫn khảo sát trường hợp đồ thị dày với mật độ cạnh lên đến $80\%$.
- **Ràng buộc về thời gian xử lý:** Thời gian tính toán cây khung cho đàn từ $1.000$ đến $10.000$ drone cần nhỏ hơn $50\text{ ms}$ để đáp ứng nhu cầu điều khiển nhanh. Quá trình tìm láng giềng từ tọa độ ba chiều sử dụng kỹ thuật chia lưới không gian (băm ô lưới kích thước $R_{\max}$) thay vì duyệt mọi cặp đỉnh $O(N^2)$.
- **Ràng buộc về bộ nhớ:** Đồ thị được lưu bằng danh sách kề tốn $O(|V| + |E|)$ bộ nhớ thay vì ma trận kề $O(|V|^2)$ (với $N = 10.000$, ma trận kề số thực cần khoảng $800\text{ MB}$ trong khi danh sách kề chỉ cần vài MB). Bản thân đống nhị thức chỉ chứa đúng $N$ nút.
- **Điều kiện kỹ thuật khi sử dụng đống nhị thức:** Do đống nhị thức không hỗ trợ thao tác tìm kiếm nhanh một khóa bất kỳ, thuật toán Prim cần duy trì thêm một mảng con trỏ ánh xạ `node_ptr[v]` ($O(|V|)$ bộ nhớ) trỏ trực tiếp tới nút đang lưu drone $v$, giúp thao tác giảm khóa (`DECREASE-KEY`) truy cập nút trong $O(1)$.

---

## 1.5. Ví dụ đầu vào, đầu ra và giải thích kết quả

Để minh họa chi tiết cách thuật toán **Prim kết hợp đống nhị thức** hoạt động, ta xét một đàn nhỏ gồm **$N = 6$ drone** ($D_0, D_1, D_2, D_3, D_4, D_5$), chọn **$D_0$ làm drone gốc**, bán kính phủ sóng $R_{\max} = 11{,}0\text{ m}$ và hàm trọng số là khoảng cách Euclid $w(u, v) = d(u, v)$.

### a) Đầu vào

Bảng tọa độ ba chiều của 6 drone:

| Drone | $x$ (m) | $y$ (m) | $z$ (m) | Pin | Vai trò |
|:---:|:---:|:---:|:---:|:---:|---|
| $D_0$ | $0$ | $0$ | $10$ | $100\%$ | Drone chỉ huy gốc |
| $D_1$ | $6$ | $0$ | $10$ | $92\%$ | Drone thành viên |
| $D_2$ | $0$ | $8$ | $10$ | $85\%$ | Drone thành viên |
| $D_3$ | $6$ | $8$ | $10$ | $78\%$ | Drone thành viên |
| $D_4$ | $10$ | $4$ | $13$ | $65\%$ | Drone thành viên |
| $D_5$ | $3$ | $12$ | $14$ | $90\%$ | Drone thành viên |

Tập cạnh liên lạc hợp lệ có khoảng cách $d(u, v) \le 11{,}0\text{ m}$ gồm $|E| = 11$ trong số 15 cặp drone; bốn cặp bị loại do vượt tầm sóng là $(D_0, D_4)$ và $(D_2, D_4)$ cùng dài $\sqrt{125} \approx 11{,}1803$, $(D_0, D_5)$ và $(D_1, D_5)$ cùng dài $13{,}0000$. Các cạnh được giữ lại (với $\sqrt{41} \approx 6{,}4031$ và $\sqrt{114} \approx 10{,}6771$):
- $(D_0, D_1) = 6{,}0000$; $(D_0, D_2) = 8{,}0000$; $(D_0, D_3) = 10{,}0000$;
- $(D_1, D_2) = 10{,}0000$; $(D_1, D_3) = 8{,}0000$; $(D_1, D_4) = \sqrt{41} \approx 6{,}4031$;
- $(D_2, D_3) = 6{,}0000$; $(D_2, D_5) = \sqrt{41} \approx 6{,}4031$;
- $(D_3, D_4) = \sqrt{41} \approx 6{,}4031$; $(D_3, D_5) = \sqrt{41} \approx 6{,}4031$; $(D_4, D_5) = \sqrt{114} \approx 10{,}6771$.

### b) Diễn biến từng bước trên đống nhị thức $Q$

Trong mỗi bước, số lượng cây nhị thức $B_k$ nằm trong $Q$ luôn tương ứng với các bit bằng $1$ trong biểu diễn nhị phân của số phần tử $|Q|$. Bảng sau ghi lại toàn bộ 6 bước trích phần tử nhỏ nhất và cập nhật khóa lân cận:

| Bước | Rút nhỏ nhất (`EXTRACT-MIN`) | Cập nhật khóa (`DECREASE-KEY`) | $\|Q\|$ (nhị phân) | Các cây nhị thức trong $Q$ sau bước |
|:---:|---|---|:---:|---|
| **0** | *(Khởi tạo)* Chèn $D_0(0)$ và $D_1 \dots D_5(\infty)$ | — | $6 = (110)_2$ | $B_1$ gốc $D_4(\infty)$ và $B_2$ gốc $D_0(0)$ |
| **1** | Rút **$D_0(0)$** ($\pi = \text{NIL}$); đảo ngược danh sách con của $D_0$ rồi hợp nhất vào $Q$ | $D_1 \leftarrow 6{,}0$; $D_2 \leftarrow 8{,}0$; $D_3 \leftarrow 10{,}0$ | $5 = (101)_2$ | $B_0$ gốc $D_1(6{,}0)$ và $B_2$ gốc $D_2(8{,}0)$ |
| **2** | Rút **$D_1(6{,}0)$** ($\pi = D_0$), thêm cạnh $(D_0, D_1)$ | $D_3 \leftarrow 8{,}0$; $D_4 \leftarrow 6{,}4031$ *(nổi 2 mức lên gốc $B_2$)* | $4 = (100)_2$ | $B_2$ gốc $D_4(6{,}4031)$ |
| **3** | Rút **$D_4(6{,}4031)$** ($\pi = D_1$), thêm cạnh $(D_1, D_4)$ | $D_3 \leftarrow 6{,}4031$ *(đổi chỗ lên trên $D_2$)*; $D_5 \leftarrow 10{,}6771$ | $3 = (011)_2$ | $B_0$ gốc $D_5(10{,}6771)$ và $B_1$ gốc $D_3(6{,}4031)$ |
| **4** | Rút **$D_3(6{,}4031)$** ($\pi = D_4$), thêm cạnh $(D_4, D_3)$ | $D_2 \leftarrow 6{,}0$; $D_5 \leftarrow 6{,}4031$ | $2 = (010)_2$ | $B_1$ gốc $D_2(6{,}0)$ |
| **5** | Rút **$D_2(6{,}0)$** ($\pi = D_3$), thêm cạnh $(D_3, D_2)$ | — | $1 = (001)_2$ | $B_0$ gốc $D_5(6{,}4031)$ |
| **6** | Rút **$D_5(6{,}4031)$** ($\pi = D_3$), thêm cạnh $(D_3, D_5)$ | — | $0$ | Đống rỗng |

Minh họa trực quan trạng thái rừng cây nhị thức tại ba mốc tiêu biểu (Bước 0, Bước 1 và Bước 2 — nơi xảy ra thao tác `DECREASE-KEY` nổi khóa qua 2 mức cha):

```text
Bước 0 (|Q| = 6 = 110₂ → gồm B1 và B2):
  head[Q] ──► [B1] D4(∞) ──────────────► [B2] D0(0)
                    │                        ├── D2(∞) ──► D1(∞)
                    └── D5(∞)                │     │
                                             │     └── D3(∞)
                                             └── (anh em phải của D2 là D1)

Bước 1 (sau khi rút D0, hợp nhất và giảm khóa D1=6, D2=8, D3=10; |Q| = 5 = 101₂):
  head[Q] ──► [B0] D1(6.0) ────────────► [B2] D2(8.0)
                                             ├── D3(10.0) ──► D5(∞)
                                             │      │
                                             │      └── D4(∞)

Bước 2 (rút D1; giảm khóa D3=8.0, sau đó giảm D4=6.4031 nổi từ lá lên gốc B2; |Q| = 4 = 100₂):
  head[Q] ──► [B2] D4(6.4031)
                   ├── D2(8.0) ──► D5(∞)
                   │      │
                   │      └── D3(8.0)
```

Ở Bước 2, nút $D_4(\infty)$ ban đầu nằm ở độ sâu 2 (lá của cây $B_2$). Khi giảm khóa xuống $6{,}4031$, $D_4$ lần lượt hoán đổi với cha là $D_3(8{,}0)$ rồi với gốc là $D_2(8{,}0)$ để trở thành gốc mới của $B_2$. Tại mỗi lần hoán đổi, ngoài việc đổi khóa và mã drone, chương trình đồng thời cập nhật lại mảng `node_ptr` sao cho `node_ptr[4]`, `node_ptr[3]`, `node_ptr[2]` luôn trỏ đúng vào nút mới tương ứng. Nhờ đó, ở Bước 3 khi giảm khóa của $D_3$ xuống $6{,}4031$, con trỏ `node_ptr[3]` vẫn tìm chính xác vị trí của $D_3$ trong thời gian $O(1)$.

### c) Đầu ra và giải thích tính tối ưu

Cây khung kết quả có gốc tại $D_0$, gồm đúng $|V| - 1 = 5$ cạnh:

```text
D0 (Gốc, chặng 0)
 └── 6,0000 m ── D1 (chặng 1)
                  └── 6,4031 m ── D4 (chặng 2)
                                   └── 6,4031 m ── D3 (chặng 3)
                                                    ├── 6,0000 m ── D2 (chặng 4)
                                                    └── 6,4031 m ── D5 (chặng 4)
```

- **Tổng trọng số tối ưu:** $W(T) = 6 + \sqrt{41} + \sqrt{41} + 6 + \sqrt{41} = 12 + 3\sqrt{41} \approx \mathbf{31{,}2094\text{ m}}$.
- **Các chỉ số cây:** chiều sâu lớn nhất bằng `4` chặng, bậc lớn nhất bằng `3` (tại drone $D_3$), toàn bộ `6/6` drone được kết nối.
- **Thống kê hoạt động của đống nhị thức:** `6` phép chèn, `6` phép rút nhỏ nhất, `9` phép giảm khóa, `10` phép hợp nhất, `6` phép liên kết cây, `5` lần hoán đổi khóa khi nổi lên, `17` phép so sánh khóa và số cây gốc đồng thời tối đa là `2` (không vượt quá cận trên $\lfloor \lg_2 6 \rfloor + 1 = 3$).
- **Giải thích tính tối ưu:** Ở mỗi bước, thuật toán luôn chọn cạnh có trọng số nhỏ nhất nối tập drone đã nằm trong cây với tập drone còn lại. Theo tính chất lát cắt của bài toán cây khung nhỏ nhất, mỗi cạnh được chọn đều là cạnh an toàn, do đó không tồn tại cây khung nào có tổng độ dài nhỏ hơn $31{,}2094\text{ m}$.
