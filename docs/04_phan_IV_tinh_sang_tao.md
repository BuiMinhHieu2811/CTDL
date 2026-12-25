# PHẦN IV. TÍNH SÁNG TẠO CỦA GIẢI PHÁP

Bên cạnh việc cài đặt đầy đủ cấu trúc đống nhị thức và thuật toán Prim chuẩn, giải pháp được mở rộng theo bốn hướng thực tiễn gắn liền với bài toán điều khiển các đàn drone trong lễ trình diễn, đi kèm thực nghiệm định lượng rõ ràng.

---

## 4.1. Kết hợp Prim với thuật toán hợp nhất đống cạnh khai thác `UNION`

Trong bài toán tìm cây khung từ một drone gốc bằng thuật toán Prim thuần túy, thao tác đặc trưng nhất của đống nhị thức là phép hợp nhất `UNION` ($O(\lg n)$) chỉ được gọi ngầm bên trong `INSERT` và `EXTRACT-MIN`, chưa bộc lộ hết ưu thế so với đống nhị phân ($\Theta(n)$).

Giải pháp vì vậy cài đặt đồng thời hai hướng tiếp cận trên cùng một cấu trúc đống: **Prim** để dựng cây truyền lệnh từ drone gốc, và **thuật toán hợp nhất nhiều đống cạnh (`MST-MERGEABLE-HEAP`)**, trong đó mỗi thành phần liên thông giữ các cạnh của mình trong một đống nhị thức riêng và hai đống được gộp trực tiếp bằng `BINOMIAL-HEAP-UNION` mỗi khi hai thành phần nối với nhau. Thuật toán thứ hai không cần drone gốc và trả về rừng khung nhỏ nhất khi đàn chưa liên thông, nên phù hợp với kịch bản nhiều nhóm drone bay hội tụ.

Kết quả thực nghiệm ở Phần III cho thấy rõ cả ưu điểm lẫn giới hạn của hướng này:
- **Riêng phép `UNION`:** khi gộp tuần tự `800` cụm (tổng `40.000` phần tử, Thí nghiệm 3A), đống nhị thức nhanh hơn đống nhị phân **`253,9 lần`** và giảm **`6.704 lần`** số phép so sánh khóa. Mức chênh này tính so với đống nhị phân dựng lại toàn bộ mảng ở mỗi bước; nếu đống nhị phân chèn từng phần tử của cụm nhỏ vào cụm lớn thì khoảng cách thu hẹp còn khoảng `10 lần`.
- **Toàn bộ thuật toán tìm cây khung (Thí nghiệm 3B):** đống nhị thức cần ít phép so sánh khóa hơn `3,2–5,0 lần` nhưng không nhanh hơn về thời gian; tại $N = 4.000$ đống nhị phân vẫn nhanh hơn (`37,26 ms` so với `53,16 ms`). Lợi thế về số phép so sánh chỉ chuyển thành lợi thế thời gian khi phép so sánh đắt hoặc khi phải gộp nhiều cụm nhỏ vào một đống lớn.
- **Phạm vi cài đặt hiện tại:** thuật toán khởi đầu từ từng drone riêng lẻ; các nhóm cất cánh thể hiện qua vị trí hình học của drone chứ chưa được dùng để dựng sẵn cây khung và đống cạnh cho từng nhóm trước khi gộp.

---

## 4.2. Mô hình trọng số kết hợp khoảng cách truyền sóng và dung lượng pin

Nếu chỉ dùng hàm trọng số khoảng cách Euclid thuần $w(u, v) = d(u, v)$, cây khung nhỏ nhất có thể đặt những drone còn ít pin (dưới $35\%$) vào vị trí nút trung chuyển gánh nhiều nhánh con. Khi một nút trung chuyển như vậy hết pin sớm, toàn bộ nhánh drone phía sau sẽ bị mất liên lạc.

**Giải pháp đề xuất:** Bổ sung yếu tố dung lượng pin vào hàm trọng số cạnh cùng với thành phần suy hao sóng theo bình phương khoảng cách:
$$w(u, v) = \alpha \left(\frac{d(u, v)}{R_{\max}}\right)^2 \cdot 100 + \beta \left(\frac{1}{\max(b_u,\, 0{,}15)} + \frac{1}{\max(b_v,\, 0{,}15)}\right) \cdot 10 \qquad (\alpha = 0{,}7,\; \beta = 0{,}3)$$

*Lưu ý về mặt toán học:* Nếu chỉ xét riêng suy hao sóng $w(u, v) = d(u, v)^2$ mà chưa cộng thêm thành phần pin, thì vì phép bình phương $d \mapsto d^2$ là hàm tăng nghiêm ngặt trên tập số dương nên thứ tự so sánh trọng số giữa mọi cặp cạnh không hề thay đổi — do đó cây khung nhỏ nhất tìm được với $d^2$ hoàn toàn trùng khớp với cây khung của khoảng cách Euclid $d$ (thể hiện rõ qua hai cột bằng nhau trên Hình 6a). Tuy nhiên, khi kết hợp tuyến tính với thành phần phạt pin $\beta(1/b_u + 1/b_v)$, bình phương khoảng cách đóng vai trò điều chỉnh sự đánh đổi phi tuyến: các cạnh quá dài bị phạt mạnh, đồng thời các drone pin yếu bị đẩy ra vị trí nút lá (bậc 1) thay vì gánh tải trung chuyển, trong khi thuật toán Prim dùng đống nhị thức vẫn giữ nguyên cấu trúc và độ phức tạp $O((|V|+|E|)\lg |V|)$.

**Ý nghĩa của thành phần pin:** Cộng thành phần phạt pin trên toàn bộ cây $T$, mỗi drone $v$ được tính đúng một lần cho mỗi cạnh kề với nó, nên:
$$\sum_{(u,v) \in E_T} \left(\frac{1}{b_u} + \frac{1}{b_v}\right) = \sum_{v \in V} \frac{\deg_T(v)}{b_v}$$
(với $b_v$ đã lấy ngưỡng sàn $0{,}15$). Như vậy, cực tiểu tổng trọng số đồng nghĩa với việc hạn chế bậc của các drone pin yếu, đúng với mục tiêu đặt ra mà vẫn giữ nguyên bài toán cây khung nhỏ nhất.

**Bảng 4.1.** So sánh hiệu quả bảo vệ drone pin yếu ($< 35\%$) giữa trọng số khoảng cách thuần và mô hình đề xuất trên đội hình cầu ($\beta = 0{,}3$):

| Quy mô $N$ | Cách tính trọng số | Tổng độ dài liên kết (m) | Chiều sâu lớn nhất (chặng) | Bậc TB drone pin yếu | Số drone pin yếu làm trung chuyển (bậc $\ge 2$) | Mức giảm nút trung chuyển pin yếu |
|---:|---|---:|---:|---:|---:|---:|
| 500 | Khoảng cách Euclid | 6.501,3 | 103 | 2,00 | 56 | — |
| 500 | **Kết hợp khoảng cách & pin** | 6.580,6 (`+1,22%`) | **51** (`-50,5%`) | **1,03** | **2** | **-96,4%** |
| 1.000 | Khoảng cách Euclid | 12.865,4 | 137 | 1,96 | 130 | — |
| 1.000 | **Kết hợp khoảng cách & pin** | 13.051,6 (`+1,45%`) | **102** (`-25,5%`) | **1,09** | **13** | **-90,0%** |
| 2.000 | Khoảng cách Euclid | 25.860,8 | 238 | 1,99 | 268 | — |
| 2.000 | **Kết hợp khoảng cách & pin** | 26.209,6 (`+1,35%`) | **187** (`-21,4%`) | **1,10** | **28** | **-89,6%** |
| **5.000** | Khoảng cách Euclid | 64.815,9 | 417 | 1,99 | 645 | — |
| **5.000** | **Kết hợp khoảng cách & pin** | **65.770,6 (`+1,47%`)** | **212 (`-49,2%`)** | **1,06** | **42** | **-93,5%** |

*Nhận xét trên đội hình cầu:* Mô hình đề xuất giảm được **`89,6% – 96,4%`** số drone pin yếu phải làm nút trung chuyển (đưa bậc trung bình của nhóm pin yếu từ `~2,0` xuống khoảng `1,03–1,10`, tức hầu hết đều trở thành nút lá), trong khi tổng chiều dài liên kết chỉ tăng **dưới `1,5%`**.

**Độ bền vững trên các đội hình khác.** Bảng 4.1 chỉ xét một đội hình với một bộ dữ liệu cho mỗi quy mô. Để kiểm tra kết quả có phụ thuộc hình dạng đội bay hay không, thí nghiệm được lặp lại trên cả 5 đội hình, mỗi đội hình 20 bộ dữ liệu sinh ngẫu nhiên, với ba mức trọng số pin $\beta$ (và $\alpha = 1 - \beta$).

**Bảng 4.2.** Hiệu quả của mô hình trọng số pin theo đội hình và hệ số $\beta$ ($N = 1.000$, trung bình 20 bộ dữ liệu, so với trọng số khoảng cách thuần; cột cuối ghi thêm giá trị nhỏ nhất và lớn nhất):

| Đội hình | $\beta$ | Số drone pin yếu làm trung chuyển | Thay đổi | Tổng độ dài liên kết | Chiều sâu cây [nhỏ nhất; lớn nhất] |
|---|---:|---:|---:|---:|---:|
| Cầu | 0,3 | 128,8 → 14,2 | −88,9% | +1,4% | −25,6% [−47,5; +2,9] |
|  | 0,6 | 128,8 → 0,1 | −100,0% | +4,1% | −24,0% [−50,4; +0,0] |
|  | 0,9 | 128,8 → 0,0 | −100,0% | +12,1% | −32,4% [−51,1; −10,2] |
| Lưới lập phương | 0,3 | 93,8 → 0,5 | −99,5% | +1,1% | −20,4% [−52,9; +15,6] |
|  | 0,6 | 93,8 → 0,1 | −99,9% | +2,2% | −29,6% [−60,0; +25,6] |
|  | 0,9 | 93,8 → 0,0 | −100,0% | +7,6% | −35,9% [−64,3; −3,9] |
| Đa cụm | 0,3 | 98,0 → 4,3 | −95,6% | +12,2% | −26,0% [−51,3; +11,6] |
|  | 0,6 | 98,0 → 0,2 | −99,8% | +27,8% | −44,2% [−67,7; −15,2] |
|  | 0,9 | 98,0 → 0,1 | −100,0% | +64,9% | −61,5% [−79,6; −34,2] |
| Xoắn ốc kép | 0,3 | 130,1 → 110,2 | −15,3% | +1,1% | −33,0% [−56,6; −2,4] |
|  | 0,6 | 130,1 → 0,1 | −100,0% | +21,2% | −82,4% [−90,7; −68,3] |
|  | 0,9 | 130,1 → 0,0 | −100,0% | +59,7% | −88,9% [−95,4; −82,2] |
| Ngẫu nhiên | 0,3 | 96,0 → 78,5 | −18,3% | +0,3% | −6,5% [−37,0; +23,8] |
|  | 0,6 | 96,0 → 37,2 | −61,2% | +2,5% | −3,8% [−44,6; +64,6] |
|  | 0,9 | 96,0 → 10,6 | −89,0% | +13,1% | −30,8% [−68,5; +7,9] |

*Nhận xét:*
- **Với $\beta = 0{,}3$, hiệu quả phụ thuộc mạnh vào đội hình.** Đội hình cầu, lưới và đa cụm giảm được `89%–99%` số nút trung chuyển pin yếu, nhưng đội hình xoắn ốc và ngẫu nhiên chỉ giảm `15%–18%`. Riêng đội hình đa cụm phải trả giá bằng `12,2%` chiều dài liên kết.
- **Nguyên nhân nằm ở sự cân bằng giữa hai thành phần trọng số.** Trên đội hình xoắn ốc, drone xếp thành chuỗi với khoảng cách kề nhau $s \approx 6{,}9\text{ m}$. Muốn đưa một drone ra khỏi vai trò trung chuyển, phải thay một cạnh dài $s$ bằng một cạnh dài $2s$, làm trọng số tăng thêm khoảng $3 \cdot 100\alpha\,(s/R_{\max})^2 \approx 12{,}6$; trong khi phần phạt pin tiết kiệm được nhiều nhất là $10\beta\,(1/0{,}25 - 1/1) = 9$. Vì vậy cây khung gần như giữ nguyên. Khi $\beta = 0{,}6$, hai giá trị này đổi thành `7,2` và `18`, và thực nghiệm cho thấy số nút trung chuyển pin yếu giảm gần như hoàn toàn (`−100,0%`), đổi lại chiều dài liên kết tăng `21,2%`.
- **$\beta$ là hệ số cần chọn theo đội hình**, không có một giá trị tốt cho mọi trường hợp: $\beta$ càng lớn càng bảo vệ được drone pin yếu nhưng đường truyền càng dài.
- **Chiều sâu cây giảm trung bình nhưng không được đảm bảo.** Hàm trọng số không chứa số chặng; ở một số bộ dữ liệu chiều sâu còn tăng (tới `+23,8%` với $\beta = 0{,}3$). Do đó đây chỉ là hiệu ứng phụ, không phải mục tiêu mà mô hình tối ưu.

---

## 4.3. Cơ chế khôi phục nhanh cây khung khi drone gặp sự cố

Trong thực tế biểu diễn, một tỉ lệ nhỏ drone ($0{,}5\% \text{–} 5\%$) có thể gặp sự cố kỹ thuật hoặc mất tín hiệu đột ngột. Khi các drone này rời khỏi mạng, cây khung hiện tại bị đứt thành nhiều mảnh rời nhau và cần được nối lại ngay.

**Giải pháp khôi phục cục bộ:** Thay vì hủy bỏ toàn bộ cây khung đang dùng để chạy lại Prim từ đầu, chương trình giữ nguyên toàn bộ các cạnh cũ còn hoạt động, dùng cấu trúc tập rời nhau xác định các thành phần bị tách, đưa các cạnh khả dụng nối giữa hai thành phần khác nhau vào một đống nhị thức, rồi rút dần cạnh nhẹ nhất để khâu nối lại thành một cây khung thống nhất.

**Chứng minh ngắn gọn tính tối ưu tuyệt đối của phương pháp khôi phục:**
Gọi $T$ là cây khung nhỏ nhất của đồ thị ban đầu $G$, $F$ là tập drone bị hỏng, và $G' = G \setminus F$ là đồ thị gồm các drone còn sống. Xét một cạnh $e$ bất kỳ còn sống sót trong rừng $T' = T \cap E(G')$. Ta thấy $e$ không bao giờ là cạnh nặng nhất của bất kỳ chu trình $C$ nào trong $G'$ — bởi vì nếu tồn tại chu trình $C$ như vậy trong $G'$ thì chính $C$ cũng là một chu trình trong đồ thị gốc $G$, mâu thuẫn với việc $e$ thuộc cây khung nhỏ nhất $T$ của $G$. Theo tính chất chu trình của cây khung nhỏ nhất, toàn bộ rừng sống sót $T'$ chắc chắn nằm trong một cây khung nhỏ nhất nào đó của $G'$. Vì thế, khi bổ sung lần lượt các cạnh cầu nhẹ nhất nối các thành phần của $T'$ bằng đống nhị thức, cây khung thu được **luôn có tổng trọng số bằng đúng cây khung nhỏ nhất** tính lại từ đầu trên $G'$.

**Bảng 4.3.** So sánh khôi phục cục bộ và chạy lại Prim toàn đàn khi có sự cố tại $N = 5.000$ drone (xu hướng tương tự tại $N = 1.000$ và $2.000$):

| Tỉ lệ hỏng | Số drone hỏng | Thành phần tách | Cầu nối thêm mới | Khôi phục cục bộ (ms) | Chạy lại Prim (ms) | Mức tăng tốc | Sai lệch trọng số so với tối ưu |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 0,5% | 25 | 25 | 24 | **1,001** | 2,202 | **2,20×** | `0,000%` |
| 1,0% | 50 | 51 | 50 | **1,406** | 2,809 | **2,00×** | `0,000%` |
| 2,0% | 100 | 100 | 99 | **2,192** | 2,487 | **1,14×** | `0,000%` |
| 5,0% | 250 | 242 | 241 | **2,528** | 2,368 | **0,94×** | `0,000%` |

![Hiệu quả mô hình trọng số kết hợp pin và khôi phục sự cố động](../results/charts/fig6_creativity_battery_fault.png)

**Hình 6.** (a) Số drone pin yếu phải làm trung chuyển trên đội hình cầu; (b) thời gian khôi phục khi có drone hỏng ($N = 5.000$)

*Phân tích thực nghiệm (Hình 6b):*
- Sai lệch trọng số bằng **`0,000%`** ở mọi mức sự cố, khớp hoàn toàn với chứng minh lý thuyết ở trên.
- Ở tỉ lệ hỏng nhỏ thường gặp ($0{,}5\% \text{–} 2\%$), khôi phục cục bộ **nhanh hơn từ `1,14×` đến `2,20×`** (tại $N = 2.000$, mức hỏng $0{,}5\%$ đạt tới **`2,98×`**).
- Khi tỉ lệ hỏng tăng lên đến `5%`, khôi phục cục bộ không còn lợi thế, thậm chí hơi chậm hơn (tỉ lệ chỉ còn `0,85×` ở $N = 1.000$, `0,92×` ở $N = 2.000$ và `0,94×` ở $N = 5.000$) vì bước lọc cạnh cầu phải duyệt qua danh sách cạnh của đồ thị (trong khi phép đo chạy lại Prim chỉ tính riêng thời gian chạy thuật toán trên đồ thị con còn sống). Từ đây có thể rút ra quy tắc vận hành hợp lý: với sự cố nhỏ ($\le 2\%$) dùng cơ chế khôi phục cục bộ; nếu hỏng diện rộng (từ khoảng $5\%$) thì nên tính lại cây khung mới toàn đàn.

---

## 4.4. Biến thể đống nhị thức lưu gốc nhỏ nhất và hệ thống trực quan hóa ba chiều

1. **Biến thể đống nhị thức lưu sẵn con trỏ gốc nhỏ nhất:**
   Trong đống nhị thức chuẩn, thao tác xem phần tử nhỏ nhất `MINIMUM(H)` tốn $O(\lg n)$ vì phải duyệt toàn bộ danh sách gốc. Biến thể này lưu thêm một con trỏ `min` tới gốc nhỏ nhất, nên `MINIMUM(H)` chỉ còn **$O(1)$**, và `EXTRACT-MIN` lấy thẳng gốc đã nhớ thay vì so sánh các khóa để tìm. Đổi lại, sau mỗi lần `INSERT`, `EXTRACT-MIN` phải duyệt danh sách gốc để cập nhật con trỏ; `DECREASE-KEY` chỉ cần so sánh thêm khi khóa mới nổi lên tới gốc.
   Kết quả ở Bảng 3.1 cho thấy sự đánh đổi: trong thuật toán Prim, biến thể này **không nhanh hơn** đống nhị thức chuẩn (`5,85 ms` so với `5,47 ms` tại $N = 10.000$) và cần nhiều phép so sánh khóa hơn (`303.005` so với `238.539`). Lý do là công việc tìm gốc nhỏ nhất không mất đi mà chỉ chuyển từ trước sang sau khi rút, còn mỗi lần `INSERT` lại tốn thêm một lượt duyệt. Biến thể này hữu ích khi ứng dụng cần xem phần tử ưu tiên cao nhất nhiều lần mà không lấy ra khỏi đống; Prim lần nào cũng lấy ra nên không hưởng lợi.

2. **Ứng dụng mô phỏng ba chiều và quan sát rừng cây nhị thức theo từng bước:**
   Chương trình giao diện trực quan (`source/python/app.py`) chạy hoàn toàn độc lập trên máy tính cá nhân, cho phép xoay/phóng to đàn drone ba chiều theo 5 đội hình (cầu, xoắn ốc kép, lưới lập phương, đa cụm, ngẫu nhiên), tô màu theo số chặng chuyển tiếp, mức pin hoặc nhóm drone. Điểm trực quan nổi bật là chế độ **chạy từng bước**: khi kéo thanh trượt từng bước của thuật toán Prim, màn hình hiển thị song song cây khung đang mở rộng trong không gian ba chiều cùng với cấu trúc rừng các cây nhị thức $B_0, B_1, B_2, \dots$ thay đổi trực tiếp sau mỗi thao tác `EXTRACT-MIN` và `DECREASE-KEY`.
