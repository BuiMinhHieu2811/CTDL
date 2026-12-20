# BÁO CÁO BÀI TẬP LỚN

## MÔN HỌC: CẤU TRÚC DỮ LIỆU VÀ THUẬT TOÁN NÂNG CAO (BẬC THẠC SĨ)

### Đề tài:
**Ứng dụng Đống nhị thức (Binomial Heap) giải bài toán tìm Cây khung nhỏ nhất (Minimum Spanning Tree – MST) cho mạng điều khiển Đàn Drone (Drone Swarm) quy mô lớn**

---

## Tóm tắt (Abstract)

Trong các màn trình diễn ánh sáng bằng đàn drone (*drone light show*) quy mô từ vài trăm đến hàng nghìn thiết bị bay không người lái, việc thiết lập một cây truyền dẫn lệnh đồng bộ xuất phát từ **một drone chỉ huy gốc (Master/Root Drone)** phủ toàn bộ đàn sao cho tổng chi phí năng lượng truyền thông là nhỏ nhất có thể được mô hình hóa trực tiếp thành bài toán **Cây khung nhỏ nhất (Minimum Spanning Tree – MST)** trên đồ thị vô hướng có trọng số trong không gian 3D.

Báo cáo này bám sát nội dung lý thuyết của bài giảng **`Slides/Lecture 9-BinomHeaps.ppt`** (kết hợp tham chiếu **`Lecture 11-Binary, BinomHeaps-Prim-Dijkstra.ppt`** và giáo trình CLRS Chương 19 & 23), triển khai hoàn toàn bằng **C++14 (`g++ -O2`)** theo đúng cấu trúc con trỏ **Con trái – Anh em phải (*Left-Child, Right-Sibling*)** và kết hợp **Python 3.12** cho tầng phân tích thống kê – trực quan hóa 3D tương tác. Hệ thống tích hợp:

1. **Thuật toán chính:** `Prim's Algorithm` sử dụng **Binomial Heap** kèm mảng ánh xạ vị trí `node_ptr[v]` đảm bảo `DECREASE-KEY` trong $O(\lg |V|)$, đạt tổng độ phức tạp $O((|V|+|E|)\lg|V|)$ — và **$O(|V|\lg|V|)$** trên mạng drone 3D tầm sóng hữu hạn ($|E| = O(|V|)$).
2. **Thuật toán mở rộng theo Slide 37–38:** `MST-MERGEABLE-HEAP` khai thác trực tiếp phép toán đặc trưng **`BINOMIAL-HEAP-UNION`** ($O(\lg n)$ so với $\Theta(n)$ của Binary Heap) cho bài toán hợp nhất nhiều tiểu đội drone (*multi-cluster swarm merge*).
3. **Các cải tiến sáng tạo bậc Thạc sĩ:** mô hình trọng số năng lượng RF kết hợp nhận thức pin (*Energy & Battery-Aware*), cơ chế khôi phục động khi drone gặp sự cố (*Dynamic Fault Recovery*), và biến thể **`Min-Cached Binomial Heap`** giảm `MINIMUM` xuống $O(1)$.

Kết quả thực nghiệm trên máy tính phổ thông (Intel Core i3-8145U, 8 GB RAM) cho thấy:
- Với **$N = 10.000$ drone** ($|E| = 46.027$ cạnh), `Prim + Binomial Heap` tìm ra MST tối ưu trong **`26,67 ms`** với bộ nhớ heap xấp xỉ **`360 KB`**, độ phù hợp tuyến tính với công thức lý thuyết $(|V|+|E|)\lg_2|V|$ đạt hệ số xác định **$R^2$ rất cao** (chi tiết ở Phần III).
- Trong kịch bản hợp nhất cụm (`UNION` trên $40.000$ phần tử chia thành 800 cụm), Binomial Heap nhanh hơn Binary Heap **`262,8 lần`** (`0,43 ms` so với `112,89 ms`) và giảm **`1.649 lần`** số phép so sánh khóa.
- Mô hình trọng số **Energy + Battery Aware** trên đàn $5.000$ drone giúp giảm **`93,5%`** số drone pin yếu ($<35\%$) phải gánh vai trò nút trung chuyển (từ `645` xuống `42` drone) trong khi tổng chiều dài liên kết chỉ tăng **`+1,47%`**.

---

## Mục lục Báo cáo

| Phần | Tập tin | Nội dung chính |
|---|---|---|
| **I** | [`01_phan_I_bai_toan.md`](./01_phan_I_bai_toan.md) | Bối cảnh & động cơ, phát biểu bài toán toán học, giả định, ràng buộc & điều kiện, ví dụ đầu vào–đầu ra 6 drone giải tay chi tiết. |
| **II** | [`02_phan_II_giai_phap.md`](./02_phan_II_giai_phap.md) | Lý thuyết cơ bản (Cây nhị thức $B_k$, bổ đề & chứng minh quy nạp, LCRS), cài đặt 7 thao tác Binomial Heap, thuật toán `DRONE-SWARM-MST-PRIM` và `MST-MERGEABLE-HEAP` (Slide 37–38). |
| **III** | [`03_phan_III_chuong_trinh_va_danh_gia.md`](./03_phan_III_chuong_trinh_va_danh_gia.md) | Kiến trúc chương trình C++14 + Python, kiểm thử bất biến, môi trường đo, kết quả 4 nhóm thí nghiệm kèm 6 biểu đồ 300 DPI và đối chứng định lượng với lý thuyết. |
| **IV** | [`04_phan_IV_tinh_sang_tao.md`](./04_phan_IV_tinh_sang_tao.md) | Bốn điểm sáng tạo cốt lõi, tài liệu tham khảo học thuật và phụ lục hướng dẫn demo + bộ câu hỏi phản biện khi thi kết thúc môn. |

---

## Liên kết nhanh tới mã nguồn và kết quả

- **Mã nguồn lõi C++14 & Python 3D Demo:** [`../source/`](../source/README.md)
- **Dữ liệu thực nghiệm CSV & vết minh họa:** [`../results/`](../results/)
- **Biểu đồ độ phân giải cao (300 DPI):** [`../results/charts/`](../results/charts/)
- **Tài liệu bài giảng gốc:** [`../Slides/Lecture 9-BinomHeaps.ppt`](../Slides/Lecture%209-BinomHeaps.ppt)
