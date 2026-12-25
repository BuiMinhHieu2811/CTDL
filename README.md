# Drone Swarm MST — Ứng dụng Binomial Heap (Đống nhị thức)

Bài tập lớn môn **Cấu trúc dữ liệu và Thuật toán nâng cao** (Bậc Thạc sĩ), bám sát nội dung `Slides/Lecture 9-BinomHeaps.ppt`.

- **Bài toán:** Tìm cây khung nhỏ nhất (Minimum Spanning Tree – MST) xuất phát từ 1 drone gốc bao trùm đàn drone hàng nghìn con trong không gian 3D.
- **Công nghệ:** C++14 (`g++ -O2`) cho toàn bộ cấu trúc dữ liệu, thuật toán và đo thực nghiệm + Python 3.13 (Matplotlib / Streamlit / Plotly) cho phân tích biểu đồ và giao diện Demo 3D tương tác.

## Cấu trúc thư mục

- [`docs/`](./docs/00_muc_luc_va_gioi_thieu.md) — Báo cáo Markdown đầy đủ 4 phần (I. Bài toán, II. Giải pháp, III. Chương trình & đánh giá, IV. Tính sáng tạo).
- [`source/`](./source/README.md) — Mã nguồn C++14 viết theo kiểu mã giả của slide (đống nhị thức, `MST_PRIM`, `MST_MERGEABLE_HEAP`, các đống đối chứng, khôi phục khi drone hỏng), bộ unit test và ứng dụng Demo 3D Python.
- [`results/`](./results/) — Dữ liệu thực nghiệm CSV, vết minh họa `example6_trace.json` và 6 biểu đồ 300 DPI trong `results/charts/`.
- [`plan/`](./plan/00_tong_quan_ke_hoach.md) — Kế hoạch tổng thể và đề cương chi tiết.

## Biên dịch & Chạy nhanh (Windows PowerShell)

```powershell
powershell -ExecutionPolicy Bypass -File .\source\build.ps1
.\source\bin\test_suite.exe
.\source\bin\drone_mst.exe                                 # vi du 6 drone, in tung buoc
.\source\bin\drone_mst.exe --mode benchmark --out .\results
.\source\bin\drone_mst.exe --mode battery --out .\results   # chi chay lai Bang 4.2 (khong do thoi gian)

python -m venv --system-site-packages .venv
.\.venv\Scripts\python.exe -m pip install -r .\source\python\requirements.txt
.\.venv\Scripts\python.exe .\source\python\analyze_benchmarks.py .\results
.\.venv\Scripts\python.exe -m streamlit run .\source\python\app.py
```
