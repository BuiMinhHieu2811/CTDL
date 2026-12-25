# Kế hoạch Phần IV (Tính sáng tạo) & Chuẩn bị Bảo vệ cuối kỳ

Ở bậc Thạc sĩ, **Phần IV — Tính sáng tạo của giải pháp** là điểm phân hóa rõ nhất giữa một bài tập cài đặt lại thuật toán cơ bản và một công trình ứng dụng có chiều sâu nghiên cứu. Tài liệu này thiết kế các điểm sáng tạo bám sát thực tế bài toán **Drone Swarm** và bản chất của **Binomial Heap**, đồng thời chuẩn bị sẵn bộ câu hỏi phản biện cho buổi thi.

---

## 1. Các Điểm Sáng tạo Cốt lõi (Đưa vào Phần IV Báo cáo & Chương trình)

### Sáng tạo 1: Khai thác trọn vẹn thao tác `UNION` $O(\lg n)$ qua bài toán Hợp nhất Tiểu đội Drone (Multi-Cluster Swarm Merge)
- **Vấn đề đặt ra:** Trong thuật toán Prim cổ điển xuất phát từ 1 đỉnh gốc, ưu thế lớn nhất của Binomial Heap là phép `UNION` trong $O(\lg n)$ chỉ được dùng ngầm bên trong `INSERT` và `EXTRACT-MIN`. Do đó, một câu hỏi phản biện kinh điển sẽ là: *"Tại sao không dùng Binary Heap cho đơn giản?"*
- **Giải pháp sáng tạo:** Mở rộng bài toán từ một đàn đơn lẻ sang **kịch bản Drone Show đa tiểu đội thực tế**:
  - Hàng nghìn drone thường được chia thành $K$ bãi đáp/tiểu đội (ví dụ 4–8 cụm drone cất cánh ở các khu vực khác nhau để tránh va chạm mặt đất).
  - Mỗi cụm quản lý hàng đợi cạnh biên bằng một **Binomial Heap riêng**. Khi các tiểu đội bay lên không trung và hội tụ thành một đội hình thống nhất (hoặc khi chạy song song theo cụm rồi gộp về 1 cây khung toàn cục theo ý tưởng **`MST-MERGEABLE-HEAP` trên Slide 38**), hệ thống hợp nhất trực tiếp các Binomial Heap trong thời gian **$O(\lg n)$** thay vì phải xây lại toàn bộ hàng đợi mất $\Theta(n)$ như Binary Heap!
- **Giá trị:** Gắn kết hoàn hảo 2 phần của `Lecture 9-BinomHeaps.ppt` (Prim ở Slide 3–4 và `MST-Mergeable-Heap` ở Slide 37–38) thành một kiến trúc thống nhất có ý nghĩa thực tiễn rõ ràng.

### Sáng tạo 2: Mô hình Trọng số Đa tiêu chí nhận thức Năng lượng RF & Pin (Energy & Battery-Aware Drone Cost)
- **Vấn đề đặt ra:** Nếu chỉ dùng khoảng cách Euclid $w(u,v) = d(u,v)$, cây khung có thể đẩy lưu lượng truyền tiếp (nhiều nhánh con) đi qua một drone đang còn rất ít pin (ví dụ 20% pin), làm drone đó sập nguồn sớm và kéo sập cả một nhánh hàng trăm drone phía sau!
- **Giải pháp sáng tạo:** Xây dựng hàm trọng số tổ hợp gắn với mô hình vật lý truyền sóng không dây (Friis Free-Space Path Loss $\propto d^\gamma$) và sức khỏe pin:
  $$w(u,v) = \alpha \left(\frac{d(u,v)}{R_{\max}}\right)^{\gamma} + \beta \cdot \left(\frac{1}{b_u} + \frac{1}{b_v}\right) \qquad (\gamma \in [2, 3], \; \alpha + \beta = 1)$$
  - Trong báo cáo, chạy so sánh cây khung tạo bởi trọng số Euclid vs trọng số Energy-Battery Aware: chứng minh mô hình đề xuất **giảm đáng kể bậc (số nhánh gánh tải) của các drone pin yếu** trong khi tổng chiều dài dây kết nối chỉ tăng không đáng kể (vài phần trăm).
- **Mở rộng tùy chọn (Hop/Degree Awareness):** Đánh giá phân bố chiều sâu cây (max hop count từ drone gốc) và đề xuất hệ số điều chỉnh nhẹ ưu tiên các nút gần gốc (giảm độ trễ truyền lệnh toàn đàn — *Shallow-Light Spanning Tree heuristic*).

### Sáng tạo 3: Cơ chế Tự phục hồi Động khi Drone gặp Sự cố hoặc Bổ sung Drone dự phòng (Dynamic Fault-Tolerance)
- **Vấn đề đặt ra:** Trong một buổi diễn với 2.000–5.000 drone, việc 1–2% drone gặp lỗi pin, nhiễu GPS hoặc cần thay thế bởi drone dự phòng là hoàn toàn có thật. Nếu mỗi lần 1 drone hỏng phải chạy lại toàn bộ MST từ đầu sẽ gây gián đoạn truyền thông toàn đàn.
- **Giải pháp sáng tạo:**
  - Khi một drone trung chuyển $u$ hỏng, cây MST $T$ bị tách thành $1 + \text{deg}_T(u)$ thành phần liên thông con.
  - Khai thác trực tiếp các thao tác động của Binomial Heap (`DELETE`, `INSERT`, `DECREASE-KEY`, `UNION`):
    - **Trường hợp mất drone (Fault):** Cô lập các nhánh bị đứt, chỉ nạp các cạnh biên giữa các thành phần rời nhau vào Binomial Heap để tái kết nối cục bộ (*Incremental Local Repair*), sau đó đo thời gian phục hồi nhanh hơn nhiều lần so với tính lại toàn đàn.
    - **Trường hợp thêm drone dự phòng (Backup Join):** Dùng `INSERT` ($O(\lg n)$) kết nối drone mới vào láng giềng có trọng số nhỏ nhất trong tầm sóng.
    - **Trường hợp nhiễu sóng thay đổi trọng số cạnh:** Minh họa cập nhật bằng `DECREASE-KEY`.

### Sáng tạo 4: Tối ưu Cấu trúc `Min-Cached Binomial Heap` & Công cụ Trực quan hóa kép (3D Swarm + Live Binomial Forest)
- **Cải tiến CTDL:** Binomial Heap chuẩn (Slide 19) tốn $O(\lg n)$ cho `MINIMUM` vì phải duyệt tối đa $\lfloor \lg n \rfloor + 1$ gốc. Ta cài đặt thêm phiên bản cải tiến **`Min-Cached Binomial Heap`** duy trì con trỏ `min`, đưa `MINIMUM` về **$O(1)$** và đánh giá thực nghiệm sự đánh đổi (overhead cập nhật con trỏ khi `DECREASE-KEY`/`UNION` vs lợi ích khi truy vấn `MINIMUM`).
- **Sáng tạo về công cụ trực quan & sư phạm:** Ứng dụng không chỉ vẽ kết quả 3D của hàng nghìn drone, mà còn có **chế độ soi cấu trúc nội tại (Binomial Forest Inspector)** hiển thị trực tiếp các cây $B_0, B_1, B_2, \dots$ thay đổi từng bước song song với quá trình mở rộng cây khung trên không gian 3D — giúp kiểm chứng trực quan từng thao tác `LINK`, `UNION`, `EXTRACT-MIN`, `DECREASE-KEY`.

---

## 2. Chuẩn bị cho Buổi thi Kết thúc môn (Hỏi đáp Phản biện)

Dưới đây là 13 câu hỏi khó mà giảng viên môn *CTDL & Thuật toán nâng cao* bậc Thạc sĩ rất hay hỏi, kèm hướng trả lời chuẩn xác để cả nhóm chuẩn bị trước:

1. **Câu 1: Trong thuật toán Prim thuần từ 1 đỉnh gốc, Binomial Heap và Binary Heap cùng có độ phức tạp $O((|V|+|E|)\lg|V|)$, thậm chí thực nghiệm Binary Heap còn nhanh hơn một chút. Vậy tại sao nhóm lại chọn Binomial Heap?**
   - *Hướng trả lời:* Thừa nhận trung thực kết quả thực nghiệm (Binary Heap lợi thế cache mảng trong Prim thuần), đồng thời chỉ rõ 2 lý do khoa học:
     1. Binomial Heap cho **đảm bảo worst-case $O(\lg n)$ trên mọi thao tác**, kể cả `UNION`, và cần ít phép so sánh khóa hơn (Prim $N = 10.000$: `238.539` so với `342.591`).
     2. Trong bài toán **Drone Swarm quy mô lớn**, các tiểu đội drone thường hoạt động/cất cánh theo cụm rồi hợp nhất (`UNION`), hoặc dùng thuật toán `MST-Mergeable-Heap` (Slide 38) — lúc này `UNION` của Binomial Heap đạt $O(\lg n)$ so với $\Theta(n)$ của Binary Heap: Thí nghiệm 3A nhanh hơn `254 lần`.
   - *Phải nói rõ nếu bị hỏi tiếp:* con số `254 lần` là của riêng phép `UNION`, so với Binary Heap dựng lại mảng (nếu Binary Heap chèn từng phần tử cụm nhỏ sang cụm lớn thì chỉ còn khoảng 10 lần, đo thử ngoài báo cáo). Trên MST hoàn chỉnh (Thí nghiệm 3B) Binomial Heap **không nhanh hơn**: `53,2 ms` so với `37,3 ms` tại $N = 4.000$ (hơi vượt ngưỡng $50\text{ ms}$, đã ghi trong phần Hạn chế), dù ít phép so sánh khóa hơn `4,9 lần`.

2. **Câu 2: Binomial Heap không hỗ trợ `SEARCH` hiệu quả (Slide 5). Làm sao nhóm thực hiện được `DECREASE-KEY(Q, v, w(u,v))` trong Prim với thời gian $O(\lg|V|)$?**
   - *Hướng trả lời:* Duy trì thêm mảng/bảng băm con trỏ `node_ptr[v]` ánh xạ trực tiếp ID drone $v \to$ địa chỉ nút trong Binomial Heap trong $O(1)$. Đặc biệt nhấn mạnh chi tiết kỹ thuật ở Slide 33 dòng 8: khi `DECREASE-KEY` nổi khóa lên và đổi chỗ `key` + `drone_id` giữa nút con $y$ và cha $z$, chương trình **phải đồng thời cập nhật lại `node_ptr[y->id] = y` và `node_ptr[z->id] = z`**, nếu không con trỏ sẽ bị sai lệch ở các bước sau!

3. **Câu 3: Tại sao trên đồ thị 3D Drone Swarm có hàng nghìn drone, độ phức tạp lại là $O(|V|\lg|V|)$ chứ không phải $O(|V|^2\lg|V|)$?**
   - *Hướng trả lời:* Vì mỗi drone có tầm phát sóng vô tuyến hữu hạn $R_{\max}$ và phải giữ khoảng cách an toàn tối thiểu $d_{\min}$ giữa các drone (không thể chồng lên nhau trong không gian 3D). Theo tính chất hình học đóng gói hình cầu trong $\mathbb{R}^3$, số láng giềng trong bán kính $R_{\max}$ bị chặn bởi hằng số $k$ (phụ thuộc tỉ số $(R_{\max}/d_{\min})^3$). Do đó $|E| \le \frac{k}{2}|V| = O(|V|)$ (đồ thị thưa), nên $O((|V|+|E|)\lg|V|) = O(|V|\lg|V|)$. (Với đồ thị dày, cận theo Slide 4 là $O(|V|^2\lg|V|)$. Thí nghiệm 2 cố định $N = 1.000$ và chỉ thay đổi mật độ nên **không** kiểm chứng trực tiếp cận này; nó cho thấy số `DECREASE-KEY` thực tế chỉ bằng `4,5%` của $|E|$ ở mật độ `80%`, nên Fibonacci Heap chưa có lợi thế về thời gian).

4. **Câu 4: Điều gì xảy ra nếu một số drone nằm ngoài tầm phát sóng $R_{\max}$ làm đồ thị không liên thông?**
   - *Hướng trả lời:* Thuật toán Prim từ drone gốc $r$ sẽ rút hết các nút có `key < +inf` thuộc thành phần liên thông chứa $r$. Khi `EXTRACT-MIN` trả về nút đầu tiên có `key == +inf`, chương trình nhận diện ngay các drone bị cô lập (không thể nhận lệnh từ gốc), có thể tiếp tục tạo **Rừng khung nhỏ nhất (MSF)** và tính toán khoảng cách tối thiểu $\Delta R$ cần tăng công suất phát (hoặc vị trí đặt thêm drone trung chuyển) để kết nối lại toàn đàn.

5. **Câu 5: Khi gọi `EXTRACT-MIN`, tại sao phải đảo ngược danh sách các nút con của gốc nhỏ nhất $x$ trước khi `UNION`?**
   - *Hướng trả lời:* Theo tính chất 4 của cây nhị thức $B_k$ (Slide 8 & 11), các con của gốc $x$ được lưu từ trái sang phải với bậc **giảm dần**: $k-1, k-2, \dots, 0$. Trong khi đó, bất biến của danh sách gốc trong Binomial Heap đòi hỏi bậc phải **tăng dần** ($0, 1, \dots, k-1$) để `BINOMIAL-HEAP-MERGE` chạy tuyến tính trong $O(\lg n)$. Vì vậy bắt buộc phải đảo ngược danh sách con (và xóa con trỏ `parent` của chúng về `NIL`) trong $O(k) = O(\lg n)$ trước khi gọi `UNION`.

6. **Câu 6: Vì sao trong `BINOMIAL-HEAP-UNION` lại có tới 4 trường hợp, đặc biệt là Case 2 khi có 3 cây liên tiếp cùng bậc $k$?**
   - *Hướng trả lời:* Khi gộp 2 danh sách gốc $H_1, H_2$, ban đầu có tối đa 2 cây cùng bậc $k$. Tuy nhiên, nếu trước đó hai cây bậc $k-1$ vừa được liên kết (`BINOMIAL-LINK`) tạo thành một cây mới bậc $k$, thì ngay sau đó có thể xuất hiện **3 cây bậc $k$ liên tiếp** (`x`, `next-x`, `sibling[next-x]`). Khi đó (Case 2, Slide 22), ta **không liên kết `x` với `next-x`** mà dịch con trỏ tiến lên 1 bước để giữ lại `x` (1 cây bậc $k$) và ở vòng lặp sau liên kết `next-x` với `sibling[next-x]` thành bậc $k+1$ — nhờ vậy duy trì đúng thứ tự bậc tăng dần!

7. **Câu 7: Trong `BINOMIAL-HEAP-INSERT`, slide ghi $O(\lg n)$, vậy chi phí cho $|V|$ lần chèn liên tiếp khi khởi tạo Prim có thật sự mất $O(|V|\lg|V|)$ không?**
   - *Hướng trả lời:* Với cách cài đặt theo slide (gọi `UNION`), **có, cận là $O(|V|\lg|V|)$**. Cần phân biệt hai đại lượng:
     - *Số phép `BINOMIAL-LINK`* có khấu hao $O(1)$: giống bộ đếm nhị phân, tổng số phép `LINK` trong $n$ lần chèn đúng bằng $n - \text{số bit 1 của } n < n$ (Bảng 3.5 đo được $\approx 1$ phép/lần chèn).
     - *Tổng chi phí* của `INSERT` vẫn là $O(\lg n)$, vì `MERGE` và vòng lặp `UNION` đi qua mọi gốc còn lại, trung bình khoảng $\frac{1}{2}\lg n$ gốc (Bảng 3.5 đo được `6,46` vòng lặp tại $n = 10.000$).
     - Muốn cả thao tác đạt khấu hao $O(1)$ phải viết `INSERT` riêng, dừng ngay khi hết nhớ. Điều này không đổi độ phức tạp của Prim, vì `EXTRACT-MIN` và `DECREASE-KEY` vẫn chiếm $O((|V|+|E|)\lg|V|)$.

8. **Câu 8: So với Fibonacci Heap có độ phức tạp Prim $O(|E| + |V|\lg|V|)$, Binomial Heap có lợi thế gì?**
   - *Hướng trả lời:*
     - Trên đồ thị thưa (như mạng Drone 3D, $|E| = O(|V|)$), cả hai có **cùng độ phức tạp tiệm cận $O(|V|\lg|V|)$**.
     - Binomial Heap có **đảm bảo worst-case $O(\lg n)$** cho từng thao tác (không bị spike đột ngột khi consolidate như Fibonacci Heap — quan trọng trong hệ thống điều khiển thời gian thực của drone), cấu trúc đơn giản hơn (ít con trỏ hơn, không cần danh sách vòng kép và cờ `mark`), ít bộ nhớ hơn và hằng số thực thi nhỏ hơn trên đồ thị thưa!

9. **Câu 9: Cây sâu tới 417 chặng ($N = 5.000$) thì truyền lệnh đồng bộ thế nào?**
   - *Hướng trả lời:* MST tối ưu tổng trọng số, không tối ưu độ trễ; đây là hạn chế đã nêu trong phần Kết luận. Hướng xử lý: ràng buộc số chặng, hoặc gửi lệnh kèm mốc thời gian thực hiện để drone cùng thực thi dù nhận lệnh lệch nhau.

10. **Câu 10: Nếu chính drone gốc bị hỏng thì sao?**
    - *Hướng trả lời:* Chương trình hiện chưa xử lý; mô phỏng sự cố không chọn drone gốc. Về thuật toán chỉ cần chọn một drone còn sống làm gốc mới, vì tập cạnh MST không phụ thuộc gốc, chỉ hướng cha–con thay đổi.

11. **Câu 11: Thời gian `5,5 ms` đã gồm dựng đồ thị chưa?**
    - *Hướng trả lời:* Chưa. Báo cáo tách riêng bước dựng đồ thị; đo thử với $N = 10.000$ bước này mất thêm khoảng `28 ms`, tổng vẫn dưới $50\text{ ms}$.

12. **Câu 12: Mô hình trọng số pin có tốt với mọi đội hình không?**
    - *Hướng trả lời:* Không với cùng một $\beta$. Bảng 4.2: $\beta = 0{,}3$ giảm `89–99%` ở đội hình cầu, lưới, đa cụm nhưng chỉ `15–18%` ở xoắn ốc, ngẫu nhiên. Trên xoắn ốc, bỏ qua một drone tốn thêm khoảng `12,6` trong khi phần phạt pin chỉ tiết kiệm tối đa `9`; tăng $\beta$ lên `0,6` thì đảo chiều (`7,2` so với `18`) và giảm được gần `100%`, đổi lại đường truyền dài thêm `21%`.

13. **Câu 13: Slide 3 dòng 10 ghi $\pi[v] \leftarrow w(u,v)$, sao báo cáo ghi $\pi[v] \leftarrow u$?**
    - *Hướng trả lời:* $\pi[v]$ lưu đỉnh cha của $v$ trong cây nên phải gán $u$; trọng số $w(u,v)$ được gán cho `key[v]` ở dòng 11.

---

## 3. Checklist chuẩn bị trước ngày thi kết thúc môn

- [ ] **Báo cáo in:** Đủ 4 phần, đánh số trang, mục lục tự động, danh mục hình vẽ & bảng biểu, tài liệu tham khảo (Vuillemin 1978, CLRS 2nd ed. (chương 19 – Binomial Heaps; từ bản 3 chương này đã bị bỏ), bài giảng môn học). In ít nhất 2 bản (1 bản nộp thầy, 1 bản nhóm cầm theo khi trình bày).
- [ ] **Máy tính & Demo offline:** Sạc đầy pin laptop + mang sạc; kiểm tra chạy ứng dụng khi **tắt hoàn toàn Wi-Fi**; chuẩn bị sẵn 3–4 kịch bản dữ liệu mẫu đã test trước (`N=6` chạy từng bước, `N=1000` Sphere 3D, `N=3000` Multi-Cluster Merge, `N=2000` Fault Recovery).
- [ ] **Mã nguồn sạch & có chú thích rõ ràng:** Sẵn sàng mở trực tiếp hàm `BINOMIAL_HEAP_UNION`, `BINOMIAL_HEAP_EXTRACT_MIN`, `BINOMIAL_HEAP_DECREASE_KEY` (trong `source/cpp/heap/binomial_heap.cpp`), `MST_PRIM` (trong `source/cpp/mst/prim.cpp`) nếu giảng viên yêu cầu xem code tại chỗ.
- [ ] **Slide tóm tắt (tùy chọn):** Chuẩn bị 8–10 slide ngắn phòng trường hợp giảng viên cho chiếu màn hình hoặc trình bày nhanh.
