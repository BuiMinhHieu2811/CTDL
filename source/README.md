# Mã nguồn: cây khung nhỏ nhất cho đàn drone bằng đống nhị thức

## Đọc theo thứ tự này

Mỗi phần gồm hai file: `.cpp` ghi nội dung các hàm, còn `.h` ghi khai báo (có những hàm nào) và nằm trong thư mục con `include/`.

| Thứ tự | File | Nội dung |
|---|---|---|
| 1 | [`cpp/heap/binomial_heap.cpp`](cpp/heap/binomial_heap.cpp) | Đống nhị thức: `insert`, `unite`, `extractMin`, `decreaseKey`, `link`, `merge`, `uniteRoots` |
| 2 | [`cpp/mst/prim.cpp`](cpp/mst/prim.cpp) | Thuật toán Prim, hàm `prim` |
| 3 | [`cpp/graph/include/drone_graph.h`](cpp/graph/include/drone_graph.h) và [`.cpp`](cpp/graph/drone_graph.cpp) | Drone, đồ thị, cách tính trọng số cạnh, ví dụ 6 drone |
| 4 | [`cpp/mst/mergeable_mst.cpp`](cpp/mst/mergeable_mst.cpp) | Hợp nhất nhiều đống cạnh bằng `UNION` |
| 5 | [`cpp/mst/repair.cpp`](cpp/mst/repair.cpp) | Khôi phục khi drone hỏng |

Các file còn lại chỉ để đối chứng (`binary_heap`, `fibonacci_heap`, `kruskal`), sinh dữ liệu (`formations`, `build_graph`), chạy thí nghiệm và xuất kết quả (`app/`).

## Cây thư mục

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

## Chạy chương trình

Mở PowerShell tại thư mục gốc của dự án:

```powershell
powershell -ExecutionPolicy Bypass -File .\source\build.ps1      # biên dịch
.\source\bin\drone_mst.exe                                      # ví dụ 6 drone, in từng bước
.\source\bin\test_suite.exe                                     # kiểm thử, phải hiện toàn [PASS]
.\source\bin\drone_mst.exe --mode benchmark --out .\results     # đo lại toàn bộ thí nghiệm
.\.venv\Scripts\python.exe .\source\python\analyze_benchmarks.py .\results   # vẽ lại biểu đồ
.\.venv\Scripts\python.exe -m streamlit run .\source\python\app.py           # mở giao diện
```

Nếu chưa có thư mục `.venv`:

```powershell
python -m venv --system-site-packages .venv
.\.venv\Scripts\python.exe -m pip install -r .\source\python\requirements.txt
```
