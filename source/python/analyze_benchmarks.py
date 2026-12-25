"""
Phân tích kết quả benchmark từ C++ (results/*.csv), kiểm chứng hồi quy lý thuyết R^2,
tỉ số chuẩn hóa c(N) = T(N) / ((|V|+|E|) lg |V|) và xuất 6 biểu đồ 300 DPI cho báo cáo.
"""
import json
import math
import os
import sys
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np
import pandas as pd


def setup_style():
    plt.rcParams.update({
        "font.family": "DejaVu Sans",
        "font.size": 10.5,
        "axes.titlesize": 12,
        "axes.titleweight": "bold",
        "axes.labelsize": 11,
        "legend.fontsize": 9.5,
        "grid.alpha": 0.3,
        "figure.dpi": 150,
    })


def linear_fit_r2(x: np.ndarray, y: np.ndarray):
    slope, intercept = np.polyfit(x, y, 1)
    y_pred = slope * x + intercept
    ss_res = float(np.sum((y - y_pred) ** 2))
    ss_tot = float(np.sum((y - np.mean(y)) ** 2))
    r2 = 1.0 - ss_res / ss_tot if ss_tot > 0 else 1.0
    return float(slope), float(intercept), float(r2), y_pred


def main():
    root_dir = Path(__file__).resolve().parents[2]
    results_dir = Path(sys.argv[1]) if len(sys.argv) > 1 else root_dir / "results"
    charts_dir = results_dir / "charts"
    charts_dir.mkdir(parents=True, exist_ok=True)
    setup_style()

    summary = {}

    # -------------------------------------------------------------------------
    # Hình 1 & Hình 2: Thí nghiệm 1 — Scaling trên đồ thị Drone 3D thưa
    # -------------------------------------------------------------------------
    exp1_path = results_dir / "exp1_sparse_scaling.csv"
    df1 = pd.read_csv(exp1_path)

    algo_labels = {
        "prim_binomial": ("Prim + Đống nhị thức", "#1f77b4", "o", "-"),
        "prim_binomial_cached": ("Prim + Đống nhị thức lưu gốc nhỏ nhất", "#17becf", "s", "--"),
        "prim_binary": ("Prim + Đống nhị phân", "#ff7f0e", "^", "-."),
        "prim_fibonacci": ("Prim + Đống Fibonacci", "#2ca02c", "D", ":"),
    }

    fig, ax = plt.subplots(figsize=(8.5, 5.2))
    for algo, (label, color, marker, ls) in algo_labels.items():
        sub = df1[df1["algorithm"] == algo].sort_values("N")
        ax.errorbar(
            sub["N"], sub["mean_ms"], yerr=sub["std_ms"],
            label=label, color=color, marker=marker, linestyle=ls,
            linewidth=2.0, markersize=6, capsize=3
        )
    ax.set_title("Thí nghiệm 1: Thời gian chạy Prim trên đàn drone 3D thưa (N = 100 → 10.000)")
    ax.set_xlabel("Số lượng drone |V| (đội hình cầu 3D)")
    ax.set_ylabel("Thời gian thực thi trung bình (ms)")
    ax.grid(True)
    ax.legend(loc="upper left")
    fig.tight_layout()
    fig.savefig(charts_dir / "fig1_sparse_scaling.png", dpi=300)
    plt.close(fig)

    # Hình 2: Đối chứng Thực nghiệm vs Lý thuyết O((|V|+|E|) lg |V|)
    sub_b = df1[df1["algorithm"] == "prim_binomial"].sort_values("N").copy()
    sub_b["theory_ops"] = (sub_b["N"] + sub_b["E"]) * np.log2(sub_b["N"])
    sub_b["c_ratio"] = sub_b["median_ms"] / sub_b["theory_ops"] * 1e6  # nano-giây / đơn vị lý thuyết
    slope, intercept, r2, y_pred = linear_fit_r2(
        sub_b["theory_ops"].to_numpy(), sub_b["median_ms"].to_numpy()
    )

    summary["exp1_prim_binomial_r2"] = round(r2, 6)
    summary["exp1_slope_ns_per_unit"] = round(slope * 1e6, 4)
    summary["exp1_intercept_ms"] = round(intercept, 5)
    summary["exp1_c_ratio_mean_ns"] = round(float(sub_b[sub_b["N"] >= 500]["c_ratio"].mean()), 3)
    summary["exp1_c_ratio_std_ns"] = round(float(sub_b[sub_b["N"] >= 500]["c_ratio"].std()), 3)

    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(12.2, 4.8))
    ax1.plot(sub_b["theory_ops"] / 1e6, sub_b["median_ms"], "o", color="#1f77b4",
             markersize=7, label="Thực nghiệm (trung vị, Prim + Đống nhị thức)")
    ax1.plot(sub_b["theory_ops"] / 1e6, y_pred, "--", color="#d62728", linewidth=2.0,
             label=f"Khớp tuyến tính lý thuyết ($R^2 = {r2:.5f}$)")
    ax1.set_title("(a) Đối chứng T(N) với (|V| + |E|) lg₂|V|")
    ax1.set_xlabel("Độ phức tạp lý thuyết (|V| + |E|)·lg₂|V|  (× 10⁶)")
    ax1.set_ylabel("Thời gian thực thi trung vị (ms)")
    ax1.grid(True)
    ax1.legend()

    ax2.plot(sub_b["N"], sub_b["c_ratio"], "s-", color="#1f77b4", linewidth=2.0, markersize=6)
    mean_tail = float(sub_b[sub_b["N"] >= 500]["c_ratio"].mean())
    ax2.axhline(mean_tail, color="#d62728", linestyle="--", linewidth=1.8,
                label=f"Trung bình (N ≥ 500): c ≈ {mean_tail:.2f} ns")
    ax2.set_title("(b) Tỉ số chuẩn hóa c(N) = T(N) / ((|V|+|E|) lg₂|V|)")
    ax2.set_xlabel("Số lượng drone |V|")
    ax2.set_ylabel("Hằng số c(N) (nano-giây / đơn vị)")
    ax2.set_ylim(bottom=0, top=max(sub_b["c_ratio"]) * 1.35)
    ax2.grid(True)
    ax2.legend()

    fig.tight_layout()
    fig.savefig(charts_dir / "fig2_theory_vs_empirical.png", dpi=300)
    plt.close(fig)

    # -------------------------------------------------------------------------
    # Hình 3: Thí nghiệm 2 — Ảnh hưởng mật độ đồ thị (Thưa -> Dày, Slide 4)
    # -------------------------------------------------------------------------
    df2 = pd.read_csv(results_dir / "exp2_density_impact.csv")
    fig, ax = plt.subplots(figsize=(8.5, 5.0))
    for algo in ["prim_binomial", "prim_binary", "prim_fibonacci"]:
        label, color, marker, ls = algo_labels[algo]
        sub = df2[df2["algorithm"] == algo].sort_values("density")
        ax.errorbar(
            sub["density"] * 100.0, sub["mean_ms"], yerr=sub["std_ms"],
            label=label, color=color, marker=marker, linestyle=ls,
            linewidth=2.0, markersize=6, capsize=3
        )
    ax.set_title("Thí nghiệm 2: Ảnh hưởng của mật độ cạnh lên Prim (N = 1.000 drone)")
    ax.set_xlabel("Mật độ đồ thị (%) — từ thưa đến dày")
    ax.set_ylabel("Thời gian thực thi trung bình (ms)")
    ax.grid(True)
    ax.legend()
    fig.tight_layout()
    fig.savefig(charts_dir / "fig3_density_impact.png", dpi=300)
    plt.close(fig)

    # -------------------------------------------------------------------------
    # Hình 4: Thí nghiệm 3 — Sức mạnh tuyệt đối của thao tác UNION (Slide 2 & 38)
    # -------------------------------------------------------------------------
    df3a = pd.read_csv(results_dir / "exp3a_union_micro.csv")
    df3b = pd.read_csv(results_dir / "exp3b_mst_mergeable.csv")

    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(12.5, 5.0))
    b_u = df3a[df3a["heap_type"] == "binomial"].sort_values("total_elements")
    a_u = df3a[df3a["heap_type"] == "binary"].sort_values("total_elements")
    ax1.errorbar(b_u["total_elements"], b_u["mean_ms"], yerr=b_u["std_ms"],
                 label="Đống nhị thức — UNION O(lg n)", color="#1f77b4", marker="o", linewidth=2.2, capsize=3)
    ax1.errorbar(a_u["total_elements"], a_u["mean_ms"], yerr=a_u["std_ms"],
                 label="Đống nhị phân — UNION Θ(n)", color="#d62728", marker="^", linestyle="--", linewidth=2.2, capsize=3)
    ax1.set_title("(a) Thử nghiệm hợp nhất các cụm đống (UNION)")
    ax1.set_xlabel("Tổng số phần tử sau hợp nhất (mỗi cụm 50 phần tử)")
    ax1.set_ylabel("Tổng thời gian hợp nhất (ms)")
    ax1.grid(True)
    ax1.legend()

    mb = df3b[df3b["algorithm"] == "mst_mergeable_binomial"].sort_values("N")
    ma = df3b[df3b["algorithm"] == "mst_mergeable_binary"].sort_values("N")
    ax2.errorbar(mb["N"], mb["mean_ms"], yerr=mb["std_ms"],
                 label="Hợp nhất cây khung (Đống nhị thức)", color="#1f77b4", marker="o", linewidth=2.2, capsize=3)
    ax2.errorbar(ma["N"], ma["mean_ms"], yerr=ma["std_ms"],
                 label="Hợp nhất cây khung (Đống nhị phân)", color="#d62728", marker="^", linestyle="--", linewidth=2.2, capsize=3)
    ax2.set_title("(b) Thuật toán hợp nhất nhiều đống cạnh trên đàn đa cụm")
    ax2.set_xlabel("Số lượng drone |V| (6 tiểu đội)")
    ax2.set_ylabel("Thời gian tìm cây khung nhỏ nhất (ms)")
    ax2.grid(True)
    ax2.legend()

    fig.tight_layout()
    fig.savefig(charts_dir / "fig4_union_advantage.png", dpi=300)
    plt.close(fig)

    max_3a_speedup = float(a_u["mean_ms"].iloc[-1] / max(b_u["mean_ms"].iloc[-1], 1e-9))
    max_3b_speedup = float(ma["mean_ms"].iloc[-1] / max(mb["mean_ms"].iloc[-1], 1e-9))
    summary["exp3a_max_speedup_binomial_vs_binary"] = round(max_3a_speedup, 2)
    summary["exp3b_max_speedup_binomial_vs_binary"] = round(max_3b_speedup, 2)

    # -------------------------------------------------------------------------
    # Hình 5: Thí nghiệm 4A — Kiểm chứng đặc tính nội tại Binomial Heap
    # -------------------------------------------------------------------------
    df4a = pd.read_csv(results_dir / "exp4a_binomial_properties.csv").sort_values("N")
    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(12.2, 4.7))
    ax1.plot(df4a["N"], df4a["theory_max_trees"], "r--", linewidth=2.0,
             label="Cận trên lý thuyết ⌊lg₂ N⌋ + 1")
    ax1.plot(df4a["N"], df4a["observed_max_trees"], "bo-", linewidth=2.0, markersize=6,
             label="Số cây tối đa đo được trong danh sách gốc")
    ax1.set_title("(a) Số cây nhị thức tối đa trong đống nhị thức")
    ax1.set_xlabel("Số phần tử N")
    ax1.set_ylabel("Số cây trong danh sách gốc")
    ax1.set_xscale("log")
    ax1.grid(True, which="both")
    ax1.legend()

    ax2.plot(df4a["N"], df4a["avg_links_per_insert"], "gs-", linewidth=2.0, markersize=6,
             label="Số phép liên kết trung bình / lần chèn")
    ax2.axhline(1.0, color="#d62728", linestyle="--", linewidth=1.8,
                label="Cận trên số phép liên kết = 1,0")
    ax2.plot(df4a["N"], df4a["avg_union_steps_per_insert"], "bo-", linewidth=2.0, markersize=6,
             label="Số vòng lặp UNION trung bình / lần chèn")
    ax2.plot(df4a["N"], np.log2(df4a["N"]) / 2, "k:", linewidth=1.8, label="(lg₂ N) / 2")
    ax2.set_title("(b) Chi phí trung bình của thao tác chèn")
    ax2.set_xlabel("Số phần tử chèn liên tiếp N")
    ax2.set_ylabel("Số thao tác trung bình / lần chèn")
    ax2.set_xscale("log")
    ax2.set_ylim(0, 9)
    ax2.grid(True, which="both")
    ax2.legend()

    fig.tight_layout()
    fig.savefig(charts_dir / "fig5_binomial_properties.png", dpi=300)
    plt.close(fig)

    # -------------------------------------------------------------------------
    # Hình 6: Thí nghiệm 4B & 4C — Bảo vệ drone pin yếu & Khôi phục sự cố động
    # -------------------------------------------------------------------------
    df4b = pd.read_csv(results_dir / "exp4b_battery_awareness.csv")
    df4c = pd.read_csv(results_dir / "exp4c_fault_recovery.csv")

    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(12.5, 4.9))
    ns = sorted(df4b["N"].unique())
    x = np.arange(len(ns))
    w = 0.25
    wm_meta = [
        ("euclidean", "Khoảng cách Euclid d(u,v)", "#7f7f7f"),
        ("rf_pathloss", "Suy hao sóng d(u,v)²", "#ff7f0e"),
        ("energy_battery", "Kết hợp khoảng cách & pin (Đề xuất)", "#2ca02c"),
    ]
    for idx, (wm, lbl, col) in enumerate(wm_meta):
        vals = [float(df4b[(df4b["N"] == n) & (df4b["weight_model"] == wm)]["low_batt_relay_count"].iloc[0]) for n in ns]
        ax1.bar(x + (idx - 1) * w, vals, width=w, label=lbl, color=col)
    ax1.set_xticks(x)
    ax1.set_xticklabels([str(n) for n in ns])
    ax1.set_title("(a) Số drone pin yếu (<35%) phải làm nút trung chuyển")
    ax1.set_xlabel("Quy mô đàn drone |V|")
    ax1.set_ylabel("Số drone pin yếu có bậc ≥ 2 (ít hơn = tốt hơn)")
    ax1.grid(True, axis="y")
    ax1.legend()

    sub_f = df4c[df4c["N"] == 5000].sort_values("fail_pct")
    x2 = np.arange(len(sub_f))
    w2 = 0.34
    ax2.bar(x2 - w2 / 2, sub_f["local_repair_ms"], width=w2,
            label="Khôi phục cục bộ (Đống nhị thức)", color="#1f77b4")
    ax2.bar(x2 + w2 / 2, sub_f["full_recompute_ms"], width=w2,
            label="Chạy lại Prim toàn đàn", color="#d62728")
    ax2.set_xticks(x2)
    ax2.set_xticklabels([f"{p:.1f}%" for p in sub_f["fail_pct"]])
    ax2.set_title("(b) Thời gian khôi phục khi hỏng drone (N = 5.000)")
    ax2.set_xlabel("Tỉ lệ drone gặp sự cố (%)")
    ax2.set_ylabel("Thời gian khôi phục trung bình (ms)")
    ax2.grid(True, axis="y")
    ax2.legend()

    fig.tight_layout()
    fig.savefig(charts_dir / "fig6_creativity_battery_fault.png", dpi=300)
    plt.close(fig)

    summary_path = results_dir / "summary_metrics.json"
    summary_path.write_text(json.dumps(summary, indent=2, ensure_ascii=False), encoding="utf-8")
    print("[Analysis] Summary:", json.dumps(summary, indent=2))
    print(f"[Analysis] Saved 6 charts to {charts_dir}")


if __name__ == "__main__":
    main()
