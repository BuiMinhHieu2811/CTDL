# Mã nguồn: cây khung nhỏ nhất cho đàn drone bằng đống nhị thức

## Cách viết

Chương trình viết bằng **hàm rời**, giống mã giả trong slide:

- Hàm viết **HOA** (`BINOMIAL_HEAP_UNION`, `MST_PRIM`, …) là hàm có trong slide: cùng tên, cùng tham số, cùng thứ tự các bước. Số ở cuối dòng (`// 9`) là số dòng của mã giả trong slide.
- Hàm viết **thường** (`newNode`, `buildGraph`, `repairTree`, …) là phần tự thêm.
- `struct` chỉ chứa dữ liệu, không có hàm bên trong.

Khác slide ở bốn điểm: `MST_PRIM` không có tham số `w` vì trọng số đã nằm sẵn trong đồ thị `G`; `BINOMIAL_HEAP_DECREASE_KEY` và `BINOMIAL_HEAP_DELETE` nhận thêm bảng `node_ptr` (nút nào đang chứa drone nào); nút lấy ra khỏi đống phải `delete` vì C++ không tự thu hồi bộ nhớ; và có bộ đếm `op` để phục vụ thí nghiệm.

## Đọc theo thứ tự này

Mỗi phần gồm hai file: `.cpp` ghi nội dung các hàm, còn `.h` ghi khai báo (có những hàm nào) và nằm trong thư mục con `include/`.

| Thứ tự | File | Nội dung |
|---|---|---|
| 1 | [`cpp/heap/include/binomial_heap.h`](cpp/heap/include/binomial_heap.h) | Cấu trúc của nút và của đống, danh sách các hàm |
| 2 | [`cpp/heap/binomial_heap.cpp`](cpp/heap/binomial_heap.cpp) | Các thao tác trên đống nhị thức |
| 3 | [`cpp/mst/prim.cpp`](cpp/mst/prim.cpp) | `MST_PRIM` |
| 4 | [`cpp/mst/mergeable_mst.cpp`](cpp/mst/mergeable_mst.cpp) | `MST_MERGEABLE_HEAP`: hợp nhất nhiều đống cạnh bằng `UNION` |
| 5 | [`cpp/graph/drone_graph.cpp`](cpp/graph/drone_graph.cpp) | Đồ thị, cách tính trọng số cạnh, ví dụ 6 drone |
| 6 | [`cpp/extra/repair.cpp`](cpp/extra/repair.cpp) | Khôi phục khi drone hỏng (mục 4.3) |

Hai thư mục còn lại không thuộc phần lý thuyết: `compare/` để đối chứng, `app/` để chạy thí nghiệm và xuất kết quả.

## Cây thư mục

```text
source/
├── build.ps1                   # Kịch bản biên dịch chương trình C++14 (-O2)
├── bin/
│   ├── drone_mst.exe           # Chương trình chính (ví dụ từng bước, mô phỏng, đo đạc)
│   └── test_suite.exe          # Bộ kiểm thử tự động
├── cpp/                        # File .cpp (nội dung); file .h (khai báo) nằm trong include/ của mỗi thư mục
│   ├── heap/                   # ĐỐNG NHỊ THỨC, theo slide
│   │   ├── binomial_heap.cpp   # MAKE, MINIMUM, LINK, MERGE, UNION, INSERT, EXTRACT-MIN, DECREASE-KEY, DELETE
│   │   └── op_count.cpp        # Bộ đếm số thao tác
│   ├── mst/                    # CÂY KHUNG NHỎ NHẤT, theo slide
│   │   ├── prim.cpp            # MST_PRIM
│   │   ├── mergeable_mst.cpp   # MST_MERGEABLE_HEAP
│   │   ├── disjoint_sets.cpp   # Các tập V[i] không giao nhau
│   │   └── spanning_tree.cpp   # Cây khung T và các chỉ số của cây
│   ├── graph/                  # ĐỒ THỊ ĐÀN DRONE
│   │   ├── drone_graph.cpp     # Drone, đồ thị, 3 hàm trọng số, ví dụ 6 drone
│   │   ├── formations.cpp      # Sinh tọa độ cho 5 đội hình
│   │   └── build_graph.cpp     # Dựng đồ thị từ tọa độ bằng cách chia lưới không gian
│   ├── compare/                # ĐỐI CHỨNG
│   │   ├── binary_heap.cpp     # Đống nhị phân
│   │   ├── fibonacci_heap.cpp  # Đống Fibonacci
│   │   ├── min_cached_heap.cpp # Đống nhị thức lưu gốc nhỏ nhất (mục 4.4)
│   │   ├── prim_compare.cpp    # Prim với ba loại đống trên
│   │   ├── mergeable_binary.cpp # MST-MERGEABLE-HEAP với đống nhị phân
│   │   └── kruskal.cpp         # Kruskal (đối chiếu kết quả)
│   ├── extra/                  # PHẦN IV
│   │   └── repair.cpp          # Khôi phục khi drone hỏng (mục 4.3)
│   ├── app/                    # CHẠY VÀ XUẤT KẾT QUẢ
│   │   ├── run_algorithm.cpp   # Chạy thuật toán theo tên, đo thời gian
│   │   ├── prim_steps.cpp      # Prim chạy từng bước để minh họa
│   │   ├── experiments.cpp     # Các thí nghiệm
│   │   └── json_output.cpp     # Xuất dữ liệu cho giao diện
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
