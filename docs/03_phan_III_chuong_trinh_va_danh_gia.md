# PHẦN III. CHƯƠNG TRÌNH VÀ ĐÁNH GIÁ

## 3.1. Cấu trúc của chương trình

Chương trình được thiết kế theo mô hình hai tầng tách biệt:
1. **Tầng lõi thuật toán và đo thực nghiệm (C++14, biên dịch tối ưu `-O2`):** Cài đặt toàn bộ các cấu trúc đống, bộ sinh dữ liệu đàn drone ba chiều, các thuật toán tìm cây khung nhỏ nhất và bộ đo thời gian. Việc cài đặt lõi bằng C++ giúp loại bỏ sai số của trình thông dịch và bộ thu gom rác khi đánh giá hiệu năng thực tế.
2. **Tầng phân tích số liệu và mô phỏng trực quan (Python 3.12):** Đọc kết quả xuất từ lõi C++ để tính hồi quy, vẽ biểu đồ phân tích và hiển thị mô phỏng đàn drone ba chiều tương tác.

Cấu trúc tổ chức mã nguồn:

```text
source/
├── build.ps1                   # Kịch bản biên dịch chương trình C++14 (-O2)
├── bin/
│   ├── drone_mst.exe           # Chương trình chính (ví dụ từng bước, mô phỏng, đo đạc)
│   └── test_suite.exe          # Bộ kiểm thử tự động
├── cpp/                        # File .cpp (nội dung); file .h (khai báo) nằm trong include/
│   ├── heap/                   # CÁC CẤU TRÚC ĐỐNG
│   │   ├── include/            # Các file .h của thư mục này
│   │   ├── binomial_heap.cpp   # Đống nhị thức (cấu trúc dữ liệu chính)
│   │   ├── min_cached_heap.cpp # Biến thể lưu gốc nhỏ nhất (mục 4.4)
│   │   ├── binary_heap.cpp     # Đống nhị phân (đối chứng)
│   │   ├── fibonacci_heap.cpp  # Đống Fibonacci (đối chứng)
│   │   └── heap_common.cpp     # Bộ đếm số thao tác, dùng chung cho các đống
│   ├── graph/                  # ĐỒ THỊ ĐÀN DRONE
│   │   ├── include/            # Các file .h của thư mục này
│   │   ├── drone_graph.cpp     # Drone, đồ thị, 3 hàm trọng số, ví dụ 6 drone
│   │   ├── formations.cpp      # Sinh tọa độ cho 5 đội hình
│   │   └── build_graph.cpp     # Dựng đồ thị từ tọa độ bằng cách chia lưới không gian
│   ├── mst/                    # CÁC THUẬT TOÁN CÂY KHUNG
│   │   ├── include/            # Các file .h của thư mục này
│   │   ├── prim.cpp            # Prim, dùng được với cả 4 loại đống
│   │   ├── mergeable_mst.cpp   # Hợp nhất nhiều đống cạnh (MST-MERGEABLE-HEAP)
│   │   ├── kruskal.cpp         # Kruskal (đối chiếu kết quả)
│   │   ├── repair.cpp          # Khôi phục khi drone hỏng (mục 4.3)
│   │   ├── disjoint_set.cpp    # Tập rời nhau
│   │   ├── spanning_tree.cpp   # Cây khung và các chỉ số của cây
│   │   └── timer.cpp           # Đồng hồ đo thời gian
│   ├── app/                    # Các thí nghiệm và xuất dữ liệu cho giao diện
│   ├── main.cpp                # Chương trình chính
│   └── test_suite.cpp          # Bộ kiểm thử
└── python/
    ├── analyze_benchmarks.py   # Hồi quy tuyến tính, tỉ số chuẩn hóa và vẽ 6 biểu đồ
    └── app.py                  # Giao diện trực quan ba chiều
```

### Kiểm thử tính đúng đắn

Trước khi tiến hành đo thời gian chạy, chương trình được kiểm tra bằng bộ kiểm thử tự động `test_suite.exe` và vượt qua toàn bộ 6 nhóm kiểm tra:

| Nhóm kiểm tra | Nội dung kiểm chứng | Kết quả |
|---|---|---|
| Kiểm thử ngẫu nhiên đống nhị thức chuẩn | Thực hiện `6.000` thao tác ngẫu nhiên xen kẽ (`INSERT`, `DECREASE-KEY`, `EXTRACT-MIN`, `DELETE`); cứ sau mỗi 25 bước kiểm tra lại 5 tính chất bất biến: mỗi cây $B_k$ có đủ $2^k$ nút, bậc gốc tăng nghiêm ngặt, thứ tự đống đúng ở mọi nút, số cây không vượt quá $\lfloor \lg_2 n \rfloor + 1$ và bảng `node_ptr` khớp hoàn toàn. | Đạt |
| Kiểm thử ngẫu nhiên biến thể lưu gốc nhỏ nhất | Thực hiện `6.000` thao tác tương tự, kiểm tra thêm con trỏ lưu gốc nhỏ nhất luôn trùng khớp với khóa nhỏ nhất thực sự trong đống. | Đạt |
| Kiểm thử hợp nhất `UNION` | Hợp nhất hai đống nhị thức độc lập (`500` và `737` phần tử), xác nhận đống thứ hai trở về rỗng, các tính chất bất biến được giữ nguyên và dãy phần tử rút ra tăng dần khớp hoàn toàn mảng đã sắp xếp. | Đạt |
| Đối chiếu chéo giữa 7 thuật toán | Chạy cả 7 cài đặt (4 biến thể Prim, 2 biến thể hợp nhất đống cạnh và Kruskal) trên `26` đồ thị khác nhau (ví dụ 6 drone, 5 loại đội hình với 3 hàm trọng số và 10 đồ thị dày ngẫu nhiên): kiểm tra không có chu trình, đủ số cạnh và sai lệch tổng trọng số nhỏ hơn $10^{-6}$. | Đạt |
| Các trường hợp biên | Đàn chỉ có `1` drone, đồ thị mất liên thông (Prim trả về cây khung của thành phần chứa gốc; thuật toán hợp nhất trả về rừng khung nhỏ nhất), và kiểm tra khôi phục sau sự cố (toàn bộ `195/195` drone còn sống được nối lại). | Đạt |
| Bộ đếm và ví dụ 6 drone | Khi chỉ chèn, số phép so sánh khóa phải đúng bằng số phép liên kết (không tính so sánh bậc); ví dụ 6 drone phải có đúng `11` cạnh, tổng trọng số `31,2094` và thứ tự rút khớp với kết quả tính tay ở mục 1.5. | Đạt |

---

## 3.2. Môi trường thực nghiệm và phương pháp đo đạc

- **Cấu hình máy thử nghiệm:** Bộ vi xử lý Intel Core i5-1035G7 (xung cơ bản 1,20 GHz, 4 nhân / 8 luồng), bộ nhớ RAM `15,72 GB`, hệ điều hành Windows 11 Pro 64-bit.
- **Trình biên dịch:** `g++` (MinGW-W64 GCC 15.2.0, 64-bit) với cờ tối ưu `-std=c++14 -O2 -Wall -Wextra -static`.
- **Bộ đo thời gian:** Dùng hàm đếm hiệu năng cao `QueryPerformanceCounter` của hệ điều hành (độ phân giải nhỏ hơn 1 micro-giây).
- **Quy trình đo đảm bảo khách quan và có thể lặp lại:**
  - Cố định hạt giống sinh số ngẫu nhiên cho từng bộ dữ liệu.
  - Chạy trước 1–2 lượt khởi động (không tính giờ) ở các Thí nghiệm 1, 2 và 3A nhằm ổn định bộ nhớ đệm của bộ xử lý.
  - Mỗi bộ dữ liệu được chạy lặp lại nhiều lần (`15` lần với $N \le 5.000$, `8` lần với $N > 5.000$ ở Thí nghiệm 1; `10` lần ở Thí nghiệm 2, 3A và 4C; `5–10` lần ở Thí nghiệm 3B). Các bảng báo cáo ghi nhận **trung bình $\pm$ độ lệch chuẩn** và **trung vị** (ít bị ảnh hưởng bởi dao động nhất thời của hệ điều hành).
  - Chạy trọn bộ thí nghiệm `4` lượt liên tiếp (tiến trình đặt ưu tiên cao, máy cắm nguồn điện) và báo cáo lượt có hệ số biến thiên trung vị thấp nhất ở các Thí nghiệm 1–3, tức lượt ít nhiễu nhất chứ không phải lượt nhanh nhất. Thời gian tuyệt đối vì vậy phụ thuộc trạng thái máy; các số đếm thao tác thì giống hệt nhau ở mọi lượt.
  - Số phép so sánh được báo cáo chỉ gồm so sánh **khóa**, không gồm so sánh bậc của các gốc trong `UNION`.
  - Tách riêng hoàn toàn thời gian sinh tọa độ/dựng đồ thị khỏi thời gian chạy thuật toán tìm cây khung nhỏ nhất.

---

## 3.3. Kết quả thực nghiệm và đối chứng với phân tích lý thuyết

### Thí nghiệm 1: Khả năng mở rộng trên đàn drone ba chiều thưa ($|E| = O(|V|)$)

Đàn drone được phân bố đều trên bề mặt hình cầu ba chiều với bán kính truyền sóng $R_{\max} = 26{,}0\text{ m}$ (số láng giềng cục bộ giới hạn tối đa 24 để tạo đồ thị thưa thực tế với $|E| \approx 5|V|$, bậc trung bình xấp xỉ `10`).

**Bảng 3.1.** Thời gian thực thi thuật toán Prim theo quy mô đàn drone $N$ (đơn vị: ms; ghi theo dạng *Trung bình $\pm$ Độ lệch chuẩn [Trung vị]*):

| $N = \|V\|$ | $\|E\|$ | Prim + Đống nhị thức | Prim + Lưu gốc nhỏ nhất | Prim + Đống nhị phân | Prim + Đống Fibonacci | Số lần `DECREASE-KEY` | Max cây gốc |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 100 | 495 | $0{,}015 \pm 0{,}005$ `[0,014]` | $0{,}015 \pm 0{,}001$ `[0,014]` | $0{,}008 \pm 0{,}001$ `[0,008]` | $0{,}051 \pm 0{,}003$ `[0,050]` | 272 | $6 \le 7$ |
| 250 | 1.212 | $0{,}043 \pm 0{,}005$ `[0,041]` | $0{,}046 \pm 0{,}008$ `[0,043]` | $0{,}022 \pm 0{,}003$ `[0,021]` | $0{,}225 \pm 0{,}038$ `[0,228]` | 681 | $7 \le 8$ |
| 500 | 2.393 | $0{,}129 \pm 0{,}009$ `[0,129]` | $0{,}146 \pm 0{,}009$ `[0,149]` | $0{,}062 \pm 0{,}005$ `[0,061]` | $0{,}304 \pm 0{,}009$ `[0,301]` | 1.386 | $8 \le 9$ |
| 1.000 | 5.369 | $0{,}360 \pm 0{,}015$ `[0,356]` | $0{,}398 \pm 0{,}009$ `[0,398]` | $0{,}200 \pm 0{,}031$ `[0,191]` | $0{,}685 \pm 0{,}014$ `[0,685]` | 2.952 | $9 \le 10$ |
| 2.000 | 10.317 | $0{,}772 \pm 0{,}056$ `[0,738]` | $0{,}931 \pm 0{,}079$ `[0,919]` | $0{,}445 \pm 0{,}059$ `[0,441]` | $1{,}448 \pm 0{,}151$ `[1,460]` | 5.795 | $10 \le 11$ |
| 3.500 | 16.466 | $1{,}844 \pm 0{,}459$ `[1,550]` | $1{,}834 \pm 0{,}256$ `[1,788]` | $0{,}839 \pm 0{,}105$ `[0,793]` | $2{,}618 \pm 0{,}188$ `[2,539]` | 9.613 | $11 \le 12$ |
| 5.000 | 25.255 | $2{,}431 \pm 0{,}275$ `[2,359]` | $2{,}860 \pm 0{,}472$ `[2,810]` | $1{,}385 \pm 0{,}215$ `[1,287]` | $3{,}785 \pm 0{,}377$ `[3,669]` | 14.293 | $12 \le 13$ |
| 7.500 | 39.067 | $3{,}943 \pm 0{,}319$ `[3,886]` | $4{,}319 \pm 0{,}251$ `[4,281]` | $2{,}105 \pm 0{,}225$ `[2,020]` | $6{,}279 \pm 0{,}317$ `[6,264]` | 21.684 | $12 \le 13$ |
| **10.000** | **46.027** | **$5{,}872 \pm 0{,}462$ `[5,774]`** | **$6{,}420 \pm 0{,}380$ `[6,375]`** | **$2{,}811 \pm 0{,}131$ `[2,783]`** | **$8{,}884 \pm 0{,}509$ `[8,924]`** | **26.811** | **$13 \le 14$** |

*Bộ nhớ ước tính của cấu trúc đống tại $N = 10.000$ trên hệ thống 64-bit:* Đống nhị phân khoảng `200 KB` (20 byte/phần tử trong mảng liên tiếp), **đống nhị thức khoảng `480 KB`** (48 byte/nút gồm cả con trỏ `node_ptr`), đống Fibonacci khoảng `640 KB` (64 byte/nút). Lưu ý rằng các cấu trúc dùng con trỏ động (`new`) trong thực tế sẽ tiêu tốn thêm một phần dung lượng quản lý của bộ cấp phát bộ nhớ trên mỗi nút so với mảng liên tiếp của đống nhị phân.

![Thời gian chạy thuật toán Prim trên đàn drone 3D thưa](../results/charts/fig1_sparse_scaling.png)

**Hình 1.** Thời gian chạy thuật toán Prim với bốn loại đống trên đàn drone ba chiều thưa ($N = 100$ đến $10.000$)

![Đối chứng thời gian thực nghiệm với độ phức tạp lý thuyết](../results/charts/fig2_theory_vs_empirical.png)

**Hình 2.** Đối chứng thực nghiệm với lý thuyết: (a) thời gian trung vị theo $(|V|+|E|)\lg_2|V|$; (b) tỉ số chuẩn hóa $c(N)$

**Đối chứng kết quả thực nghiệm với phân tích lý thuyết (Hình 1 và Hình 2):**
1. **Độ phù hợp chặt chẽ với công thức lý thuyết:** Khi biểu diễn thời gian thực thi trung vị $T(N)$ của thuật toán `Prim + Đống nhị thức` theo hàm độ phức tạp lý thuyết $f(|V|, |E|) = (|V| + |E|)\lg_2 |V|$ (Hình 2a), đường hồi quy tuyến tính đạt hệ số xác định **$R^2 = 0{,}98648$** với độ dốc `7,34 ns` cho mỗi đơn vị thao tác lý thuyết.
2. **Tỉ số chuẩn hóa $c(N) = T(N) / ((|V| + |E|)\lg_2 |V|)$ bị chặn trong một khoảng hẹp:** Từ $N = 500$ đến $N = 10.000$ (Hình 2b), khối lượng lý thuyết $(|V|+|E|)\lg_2|V|$ tăng khoảng `29 lần` trong khi $c(N)$ chỉ nằm trong khoảng `5,0–7,8 ns`, trung bình **$c \approx 6{,}17 \pm 0{,}92\text{ ns}$**. Tỉ số này còn tăng dần theo $N$, nhưng số phép so sánh khóa chia cho cùng khối lượng đó gần như không đổi (`0,28–0,32`). Như vậy số thao tác tăng đúng theo lý thuyết, còn thời gian cho mỗi thao tác tăng, nhiều khả năng vì các nút nằm rải rác trong bộ nhớ nên bộ nhớ đệm kém hiệu quả hơn khi đống lớn dần. Kết quả phù hợp với cận **$O((|V| + |E|)\lg |V|)$** — trên mạng drone ba chiều thưa là **$O(|V|\lg |V|)$**.
3. **So sánh hằng số thực tế giữa ba loại đống trong thuật toán Prim:**
   - **Đống nhị phân nhanh hơn đống nhị thức khoảng $2{,}1\times$** tại $N = 10.000$ (`2,81 ms` so với `5,87 ms`), dù thực hiện nhiều phép so sánh khóa hơn (`342.591` so với `238.539`) và dù cùng bậc tiệm cận $O((|V|+|E|)\lg|V|)$. Nguyên nhân nằm ở đặc điểm kiến trúc phần cứng: đống nhị phân lưu trong mảng liên tiếp nên tận dụng rất tốt bộ nhớ đệm của bộ xử lý, còn đống nhị thức phải truy cập gián tiếp qua các con trỏ cha–con–anh em và cấp phát từng nút riêng lẻ.
   - **Đống Fibonacci chậm nhất trên đồ thị thưa (`8,88 ms`)** dù thực hiện ít phép so sánh nhất (`148.300` so với `238.539` của đống nhị thức và `342.591` của đống nhị phân). Điều này phản ánh đúng hằng số phụ khá lớn của thao tác quản lý danh sách liên kết vòng kép và cắt tầng.
   - **Đáp ứng yêu cầu thời gian thực:** Với `10.000` drone, `Prim + Đống nhị thức` chỉ tốn **`~5,9 ms`**, dư sức đáp ứng yêu cầu điều khiển nhanh trong thực tế (nhỏ hơn ngưỡng $50\text{ ms}$ hơn 8 lần).

---

### Thí nghiệm 2: Ảnh hưởng của mật độ đồ thị (từ thưa đến dày)

Cố định số lượng drone $N = 1.000$, tăng dần mật độ cạnh từ `2%` (`10.890` cạnh) lên `80%` (`399.694` cạnh) để kiểm chứng hành vi của ba cấu trúc đống khi chuyển từ đồ thị thưa sang đồ thị dày.

**Bảng 3.2.** Thời gian chạy (ms) và số phép so sánh khóa của Prim theo mật độ đồ thị ($N = 1.000$):

| Mật độ | $\|E\|$ | `DECREASE-KEY` | Đống nhị thức (ms / so sánh) | Đống nhị phân (ms / so sánh) | Đống Fibonacci (ms / so sánh) |
|---:|---:|---:|---:|---:|---:|
| 2% | 10.890 | 3.265 | $0{,}44 \pm 0{,}04$ / `18.070` | $0{,}28 \pm 0{,}01$ / `25.933` | $0{,}95 \pm 0{,}07$ / `17.383` |
| 5% | 25.895 | 4.772 | $0{,}58 \pm 0{,}02$ / `20.206` | $0{,}43 \pm 0{,}01$ / `28.341` | $1{,}15 \pm 0{,}10$ / `21.149` |
| 15% | 75.905 | 7.821 | $1{,}03 \pm 0{,}06$ / `23.572` | $0{,}94 \pm 0{,}05$ / `31.667` | $1{,}59 \pm 0{,}09$ / `27.699` |
| 30% | 150.181 | 10.994 | $1{,}75 \pm 0{,}04$ / `27.057` | $1{,}58 \pm 0{,}09$ / `35.539` | $2{,}17 \pm 0{,}07$ / `33.946` |
| 50% | 250.069 | 13.567 | $2{,}50 \pm 0{,}06$ / `29.798` | $2{,}38 \pm 0{,}08$ / `38.298` | $3{,}32 \pm 0{,}28$ / `39.256` |
| **80%** | **399.694** | **17.808** | **$3{,}83 \pm 0{,}24$ / `34.088`** | **$3{,}49 \pm 0{,}18$ / `42.385`** | **$4{,}96 \pm 1{,}91$ / `47.409`** |

![Ảnh hưởng của mật độ đồ thị lên thuật toán Prim](../results/charts/fig3_density_impact.png)

**Hình 3.** Ảnh hưởng của mật độ cạnh lên thời gian chạy Prim ($N = 1.000$)

*Nhận xét (Hình 3):* Khi mật độ đồ thị tăng gấp 40 lần (`2% → 80%`), số lệnh `DECREASE-KEY` chỉ tăng hơn 5 lần (`3.265 → 17.808`). Số phép so sánh của đống Fibonacci tăng từ `17.383` lên `47.409`, tức khoảng `2,1` phép cho mỗi lệnh `DECREASE-KEY` tăng thêm — một hằng số nhỏ, phù hợp với chi phí giảm khóa khấu hao $O(1)$. Tuy vậy, ưu thế tiệm cận của đống Fibonacci trên đồ thị dày **chưa thể hiện ở thời gian chạy**: tại mật độ `80%` nó vẫn chậm hơn (`4,96 ms` so với `3,83 ms` của đống nhị thức và `3,49 ms` của đống nhị phân). Lý do là số lệnh `DECREASE-KEY` thực tế chỉ bằng `4,5%` của $|E|$, thấp hơn nhiều so với cận trên $|E|$ dùng trong phân tích trường hợp xấu nhất, và mỗi khóa thường chỉ nổi lên rất ít mức; khi đó phần lớn thời gian là duyệt danh sách kề, giống nhau ở cả ba phiên bản. Từ mật độ `15%` trở lên, thời gian của đống nhị thức và đống nhị phân khá sát nhau.

---

### Thí nghiệm 3: Đánh giá ưu thế của phép hợp nhất `UNION` (Đống nhị thức $O(\lg n)$ so với Đống nhị phân $\Theta(n)$)

#### 3A. Thử nghiệm hợp nhất liên tiếp các cụm đống
Gộp tuần tự $K$ cụm đống (mỗi cụm 50 phần tử) vào một đống tổng duy nhất bằng thao tác `UNION`, với tổng số phần tử tăng từ `1.000` đến `40.000`.

**Bảng 3.3.** So sánh tốc độ và số phép so sánh khóa của thao tác hợp nhất `UNION`:

| Tổng phần tử | Số cụm ($K$) | Số lần `UNION` | Đống nhị thức (ms) | Đống nhị phân (ms) | Mức tăng tốc | So sánh (Nhị thức) | So sánh (Nhị phân) |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 1.000 | 20 | 19 | $0{,}00063 \pm 0{,}00032$ | $0{,}027 \pm 0{,}010$ | 42,7× | 54 | 11.200 |
| 2.000 | 40 | 39 | $0{,}00160 \pm 0{,}00040$ | $0{,}108 \pm 0{,}036$ | 67,4× | 114 | 42.588 |
| 5.000 | 100 | 99 | $0{,}00361 \pm 0{,}00148$ | $0{,}427 \pm 0{,}058$ | 118,3× | 295 | 256.703 |
| 10.000 | 200 | 199 | $0{,}01071 \pm 0{,}00335$ | $1{,}668 \pm 0{,}089$ | 155,7× | 595 | 1.014.282 |
| 20.000 | 400 | 399 | $0{,}03440 \pm 0{,}00585$ | $6{,}478 \pm 0{,}248$ | 188,3× | 1.195 | 4.028.201 |
| **40.000** | **800** | **799** | **$0{,}11687 \pm 0{,}01523$** | **$24{,}131 \pm 0{,}898$** | **206,5×** | **2.395** | **16.056.666** |

#### 3B. Thuật toán hợp nhất nhiều đống cạnh (`MST-MERGEABLE-HEAP`) trên đàn 6 nhóm drone
Khảo sát đầy đủ 6 kích thước đàn từ `200` đến `4.000` drone chia thành 6 nhóm cất cánh riêng biệt:

**Bảng 3.4.** Kết quả thuật toán `MST-MERGEABLE-HEAP` dùng đống nhị thức so với đống nhị phân:

| $N$ (6 nhóm) | $\|E\|$ | Đống nhị thức (ms / so sánh) | Đống nhị phân (ms / so sánh) | Tỉ lệ giảm số phép so sánh |
|---:|---:|---:|---:|---:|
| 200 | 2.654 | $0{,}90 \pm 0{,}06$ / `31.916` | $0{,}84 \pm 0{,}09$ / `100.884` | 3,16× |
| 500 | 8.574 | $3{,}82 \pm 0{,}56$ / `140.833` | $3{,}20 \pm 0{,}22$ / `444.313` | 3,15× |
| 1.000 | 18.482 | $6{,}13 \pm 0{,}77$ / `197.988` | $6{,}59 \pm 0{,}34$ / `888.793` | 4,49× |
| 1.500 | 28.437 | $9{,}25 \pm 1{,}42$ / `299.434` | $12{,}81 \pm 3{,}20$ / `1.508.035` | 5,04× |
| 2.500 | 48.348 | $17{,}32 \pm 0{,}81$ / `560.176` | $17{,}78 \pm 1{,}00$ / `2.736.871` | 4,89× |
| **4.000** | **78.360** | **$40{,}21 \pm 1{,}60$ / `1.166.913`** | **$35{,}16 \pm 1{,}61$ / `5.766.719`** | **4,94×** |

![Ưu thế của phép hợp nhất trên đống nhị thức so với đống nhị phân](../results/charts/fig4_union_advantage.png)

**Hình 4.** (a) Hợp nhất liên tiếp các cụm đống; (b) thuật toán hợp nhất nhiều đống cạnh trên đàn đa cụm

**Phân tích sâu hai kết quả đối lập thú vị trên Hình 4:**
- **Ở Thí nghiệm 3A (Hình 4a):** Khi hợp nhất liên tiếp từng cụm nhỏ vào một đống tổng đang phình to (tình huống tương ứng với việc gom dần từng nhóm drone về đội hình trung tâm), đống nhị phân phải dựng lại toàn bộ mảng ở mỗi bước nên tổng chi phí tăng theo dạng **bậc hai $\Theta(K^2)$** (vọt lên `24,13 ms` và hơn `16 triệu` phép so sánh). Ngược lại, **đống nhị thức chạy gần như sát trục hoành ở `0,12 ms` (`2.395` phép so sánh) — nhanh gấp `206,5 lần` và ít hơn `6.704 lần` số phép so sánh**, minh chứng trọn vẹn độ phức tạp $O(\lg n)$ của phép `UNION`.
- **Ở Thí nghiệm 3B (Hình 4b):** Dù đống nhị thức luôn thực hiện **ít phép so sánh khóa hơn từ `3,2` đến `5,0 lần`** (`1,17 triệu` so với `5,77 triệu` tại $N = 4.000$), đống nhị thức vẫn không nhanh hơn về thời gian: hai loại đống xấp xỉ nhau trong phạm vi sai số đo khi $N$ từ $1.000$ đến $2.500$, còn tại $N = 4.000$ đống nhị phân nhanh hơn (`35,16 ms` so với `40,21 ms`). Cả hai đều nằm dưới ngưỡng $50\text{ ms}$ đặt ra ở mục 1.4. Hiện tượng này đến từ hai nguyên nhân rõ ràng:
  1. *Thứ tự chọn thành phần hợp nhất:* Chương trình điều phối các tập đỉnh bằng hàng đợi vòng tròn (gộp cân bằng theo từng tầng kích thước gấp đôi), nên tổng kích thước mảng mà đống nhị phân phải xây lại qua $\lg |V|$ tầng chỉ là $O(|E|\lg |V|)$ thay vì rơi vào trường hợp xấu nhất $\Theta(|V|\cdot|E|)$ như ở Thí nghiệm 3A.
  2. *Chi phí cấp phát bộ nhớ động:* Thuật toán chèn $2|E| = 156.720$ cạnh vào các đống; với đống nhị thức, mỗi cạnh cần cấp phát và giải phóng một nút động riêng lẻ (tốn thời gian gọi bộ cấp phát và phân mảnh bộ nhớ), trong khi đống nhị phân chỉ dùng mảng liên tiếp.

Kết quả đối chiếu này cho thấy vai trò thiết thực của thực nghiệm: đống nhị thức vượt trội tuyệt đối trong các bài toán có nhiều phép hợp nhất bất đối xứng (nhiều nhóm nhỏ gom vào nhóm lớn) hoặc khi trọng số so sánh phức tạp; còn với bài toán chỉ gọi `EXTRACT-MIN` và `DECREASE-KEY` trên mảng khóa số thực đơn giản, ưu thế bộ nhớ đệm của đống nhị phân vẫn rất đáng kể.

---

### Thí nghiệm 4: Kiểm chứng đặc tính nội tại của đống nhị thức

Chèn liên tiếp $N$ phần tử ngẫu nhiên vào một đống nhị thức rỗng (từ $N = 64$ đến $N = 10.000$, bao gồm các giá trị đặc biệt $2^k - 1$ có toàn bộ bit nhị phân bằng 1) để kiểm chứng hai tính chất lý thuyết quan trọng: số cây gốc tối đa và chi phí trung bình của thao tác `INSERT` (số phép liên kết và số vòng lặp `UNION`).

**Bảng 3.5.** Kiểm chứng số cây tối đa, số phép liên kết và số vòng lặp `UNION` trung bình khi chèn liên tiếp $N$ phần tử:

| $N$ phần tử chèn | Cận trên lý thuyết $\lfloor \lg_2 N \rfloor + 1$ | Số cây tối đa đo được | Tổng số phép liên kết | Trung bình liên kết / lần chèn | Trung bình vòng lặp `UNION` / lần chèn |
|---:|---:|---:|---:|---:|---:|
| 64 | 7 | 6 | 63 | `0,98438` | `3,00` |
| 127 ($2^7 - 1$) | 7 | **7** | 120 | `0,94488` | `3,47` |
| 255 ($2^8 - 1$) | 8 | **8** | 247 | `0,96863` | `3,98` |
| 500 | 9 | 8 | 494 | `0,98800` | `4,43` |
| 1.000 | 10 | 9 | 994 | `0,99400` | `4,93` |
| 2.047 ($2^{11} - 1$) | 11 | **11** | 2.036 | `0,99463` | `5,50` |
| 4.095 ($2^{12} - 1$) | 12 | **12** | 4.083 | `0,99707` | `6,00` |
| 5.000 | 13 | 12 | 4.995 | `0,99900` | `5,96` |
| 8.191 ($2^{13} - 1$) | 13 | **13** | 8.178 | `0,99841` | `6,50` |
| **10.000** | **14** | **13** | **9.995** | **`0,99950`** | **`6,46`** |

![Kiểm chứng các tính chất nội tại của đống nhị thức](../results/charts/fig5_binomial_properties.png)

**Hình 5.** (a) Số cây tối đa trong danh sách gốc; (b) số phép liên kết và số vòng lặp `UNION` trung bình mỗi lần chèn

*Nhận xét (Hình 5):*
- Số cây trong danh sách gốc luôn nhỏ hơn hoặc bằng $\lfloor \lg_2 N \rfloor + 1$, và chạm chính xác dấu bằng tại mọi giá trị $N = 2^k - 1$ (`127`, `255`, `2.047`, `4.095`, `8.191`), khớp tuyệt đối với mối liên hệ biểu diễn nhị phân.
- Số phép liên kết trung bình trên mỗi lần chèn tiến sát về **`1,0000`** (`0,99950` tại $N = 10.000$), đồng nhất hoàn toàn với công thức chính xác $N - \text{số bit 1 của } N$: *số phép liên kết* có chi phí khấu hao $O(1)$.
- Ngược lại, số vòng lặp `UNION` trung bình trên mỗi lần chèn tăng dần từ `3,00` ($N = 64$) lên `6,46` ($N = 10.000$), bám sát $\frac{1}{2}\lg_2 N$ (bằng số bit 1 trung bình của kích thước đống). Vì vậy *tổng chi phí* của `INSERT` cài đặt qua `UNION` là **$O(\lg n)$**, đúng như bảng độ phức tạp lý thuyết.
