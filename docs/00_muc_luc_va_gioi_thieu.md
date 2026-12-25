<div align="center">

**HỌC VIỆN KỸ THUẬT QUÂN SỰ**

<br>

<img src="logo_hvktqs.png" alt="Logo Học viện Kỹ thuật Quân sự" width="180">

<br>

# BÀI TẬP LỚN

## Môn học: Cấu trúc dữ liệu và giải thuật nâng cao

<br>

### Đề tài:

**Triển khai thuật toán tìm cây khung nhỏ nhất với đống nhị thức cho bài toán kết nối các đàn drone trong lễ trình diễn ánh sáng**

<br><br>

| | |
|---|---|
| **Giảng viên hướng dẫn:** | [Họ và tên giảng viên] |
| **Nhóm thực hiện:** | [Tên nhóm] |
| **Thành viên:** | [Họ và tên – Lớp] |
| | [Họ và tên – Lớp] |
| | [Họ và tên – Lớp] |
| | [Họ và tên – Lớp] |

<br><br>

**HÀ NỘI - 2026**

</div>

<div style="page-break-after: always;"></div>

## Tóm tắt

Trong các lễ trình diễn ánh sáng bằng thiết bị bay không người lái (drone) quy mô từ vài trăm đến hàng nghìn thiết bị bay đồng thời trong không gian ba chiều, việc thiết lập một mạng truyền lệnh đồng bộ phủ toàn bộ đàn drone sao cho tổng chi phí năng lượng truyền thông là nhỏ nhất đóng vai trò quyết định đến độ ổn định và thời lượng trình diễn. Bài toán này được mô hình hóa thành bài toán tìm **cây khung nhỏ nhất (MST)** trên đồ thị vô hướng có trọng số trong không gian ba chiều, bao gồm cả bài toán dựng cây truyền dẫn xuất phát từ một drone chỉ huy gốc lẫn bài toán liên kết, hợp nhất nhiều nhóm drone cất cánh độc lập.

Báo cáo trình bày cơ sở lý thuyết, cách cài đặt và đánh giá thực nghiệm cấu trúc dữ liệu **đống nhị thức (Binomial Heap)** theo quy tắc biểu diễn *con trái – anh em phải* kết hợp với hai hướng tiếp cận thuật toán:
1. **Thuật toán Prim sử dụng đống nhị thức**, kết hợp mảng ánh xạ vị trí nút để thực hiện thao tác giảm khóa trong thời gian $O(\lg |V|)$, đạt tổng độ phức tạp $O((|V| + |E|)\lg |V|)$ — và rút xuống $O(|V|\lg |V|)$ trên mạng drone ba chiều thưa.
2. **Thuật toán tìm cây khung nhỏ nhất bằng hợp nhất nhiều đống cạnh**, khai thác trực tiếp phép hợp nhất hai đống nhị thức trong $O(\lg n)$ (so với $\Theta(n)$ của đống nhị phân) cho kịch bản hợp nhất nhiều nhóm drone.

Toàn bộ cấu trúc dữ liệu, thuật toán và phép đo được cài đặt bằng ngôn ngữ C++14 (`g++ -O2`), kết hợp Python để phân tích thống kê, vẽ biểu đồ và xây dựng chương trình mô phỏng trực quan ba chiều. Kết quả thực nghiệm cho thấy:
- Với quy mô **$N = 10.000$ drone** ($|E| = 46.027$ cạnh liên kết khả dụng), thuật toán Prim dùng đống nhị thức tìm ra cây khung nhỏ nhất trong thời gian trung vị **`6,46 ms`** (trung bình `6,48 ms`), khớp rất sát với đường tăng trưởng lý thuyết $(|V| + |E|)\lg_2|V|$ với hệ số xác định **$R^2 = 0{,}9836$**.
- Trong phép đo hợp nhất liên tiếp `800` nhóm phần tử (tổng `40.000` phần tử), đống nhị thức nhanh hơn đống nhị phân dựng lại mảng ở mỗi bước **`93,0 lần`** (`0,20 ms` so với `18,94 ms`) và giảm **`6.704 lần`** số phép so sánh khóa. Tuy nhiên, khi áp dụng vào thuật toán tìm cây khung hoàn chỉnh, đống nhị thức tuy cần ít phép so sánh khóa hơn `3,2–5,0 lần` nhưng **không nhanh hơn về thời gian**: hai loại đống ngang nhau khi $N \le 1.500$, và tại $N = 4.000$ đống nhị phân nhanh hơn (`37,3 ms` so với `50,8 ms`) nhờ lưu trữ trong mảng liên tiếp.
- Mô hình trọng số đề xuất kết hợp khoảng cách và dung lượng pin, thử trên 5 đội hình với 20 bộ dữ liệu mỗi đội hình ($N = 1.000$), giảm **`89%–99%`** số drone pin yếu ($< 35\%$) phải làm trung chuyển ở các đội hình cầu, lưới và đa cụm, với tổng chiều dài liên kết tăng từ `1,1%` đến `12,2%`. Trên đội hình xoắn ốc và ngẫu nhiên, mức giảm chỉ đạt `15%–18%` với hệ số mặc định và cần tăng trọng số của thành phần pin.

---

## Mục lục

- **PHẦN I. BÀI TOÁN**
  - 1.1. Bối cảnh và động cơ
  - 1.2. Phát biểu bài toán
  - 1.3. Các giả định
  - 1.4. Ràng buộc và điều kiện
  - 1.5. Ví dụ đầu vào, đầu ra và giải thích kết quả
- **PHẦN II. GIẢI PHÁP**
  - 2.1. Lý thuyết cơ bản về các cấu trúc dữ liệu và thuật toán sử dụng
  - 2.2. Cấu trúc dữ liệu và thuật toán chính sử dụng giải quyết bài toán
- **PHẦN III. CHƯƠNG TRÌNH VÀ ĐÁNH GIÁ**
  - 3.1. Cấu trúc của chương trình
  - 3.2. Môi trường thực nghiệm và phương pháp đo đạc
  - 3.3. Kết quả thực nghiệm và đối chứng với phân tích lý thuyết
- **PHẦN IV. TÍNH SÁNG TẠO CỦA GIẢI PHÁP**
  - 4.1. Kết hợp Prim với thuật toán hợp nhất đống cạnh khai thác `UNION` $O(\lg n)$
  - 4.2. Mô hình trọng số kết hợp suy hao khoảng cách và dung lượng pin
  - 4.3. Cơ chế khôi phục nhanh cây khung khi drone gặp sự cố
  - 4.4. Biến thể đống nhị thức lưu gốc nhỏ nhất và hệ thống trực quan hóa ba chiều
- **KẾT LUẬN**
  - Kết quả đạt được
  - Hạn chế
  - Hướng phát triển
- **TÀI LIỆU THAM KHẢO**
