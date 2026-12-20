# Mã nguồn Chương trình: Drone Swarm MST với Binomial Heap

Kiến trúc **Hybrid C++14 (Lõi thuật toán & Benchmark) + Python 3.12 (Phân tích & Demo 3D)**.

## Cấu trúc thư mục

```text
source/
├── build.ps1                          # Script biên dịch C++14 (g++ -O2)
├── bin/                               # File thực thi sau khi biên dịch (drone_mst.exe, test_suite.exe)
├── cpp/
│   ├── core/
│   │   ├── heap_stats.hpp             # Bộ đếm thao tác nội tại (links, unions, swaps, comparisons)
│   │   ├── binomial_heap.hpp          # BinomialHeap chuẩn Slide 9 (LCRS) + MinCachedBinomialHeap
│   │   ├── binary_heap.hpp            # Indexed Binary Min-Heap (O(lg n) decrease_key, Theta(n) union)
│   │   ├── fibonacci_heap.hpp         # Fibonacci Heap đối chứng (Slide 2, 4, 39)
│   │   └── dsu.hpp                    # Disjoint Set Union (phục vụ Slide 38 & kiểm chứng)
│   ├── graph/
│   │   └── drone_swarm.hpp            # Mô hình đàn drone 3D, 5 đội hình, 3D Spatial Grid, trọng số RF+Pin
│   ├── algorithms/
│   │   └── mst_algorithms.hpp         # Prim (4 biến thể), MST-Mergeable-Heap (Slide 38), Kruskal, Fault Recovery
│   ├── main.cpp                       # Chương trình CLI chính (demo / trace / merge / fault / benchmark)
│   └── test_suite.cpp                 # Bộ kiểm thử đơn vị & kiểm tra bất biến Binomial Heap
└── python/
    ├── requirements.txt               # Thư viện Python cho vẽ biểu đồ & Demo 3D
    ├── analyze_benchmarks.py          # Tính hồi quy R^2, tỉ số chuẩn hóa c(N) & xuất 6 biểu đồ 300 DPI
    └── app.py                         # Ứng dụng Demo 3D tương tác (Streamlit + Plotly)
```

## Hướng dẫn biên dịch & chạy nhanh (Windows PowerShell)

### 1. Biên dịch C++ & Chạy Unit Tests
```powershell
powershell -ExecutionPolicy Bypass -File D:\ctdl\source\build.ps1
D:\ctdl\source\bin\test_suite.exe
```

### 2. Chạy toàn bộ bộ thực nghiệm Benchmark (xuất CSV vào `results/`)
```powershell
D:\ctdl\source\bin\drone_mst.exe --mode benchmark --out D:\ctdl\results
```

### 3. Vẽ biểu đồ phân tích 300 DPI & Chạy ứng dụng Demo 3D
```powershell
pip install -r D:\ctdl\source\python\requirements.txt
python D:\ctdl\source\python\analyze_benchmarks.py D:\ctdl\results
streamlit run D:\ctdl\source\python\app.py
```
