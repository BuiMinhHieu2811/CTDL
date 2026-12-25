"""
Ứng dụng Demo Trực quan 3D — Ứng dụng Binomial Heap tìm Cây khung nhỏ nhất (MST) cho Đàn Drone
Chạy 100% offline: gọi trực tiếp lõi C++ `source/bin/drone_mst.exe` qua CLI JSON.
Lệnh chạy: streamlit run source/python/app.py
"""
import json
import subprocess
from collections import deque
from pathlib import Path

import pandas as pd
import plotly.graph_objects as go
import streamlit as st

ROOT_DIR = Path(__file__).resolve().parents[2]
EXE_PATH = ROOT_DIR / "source" / "bin" / "drone_mst.exe"
RESULTS_DIR = ROOT_DIR / "results"


def run_cpp_cli(args: list[str]) -> dict:
    if not EXE_PATH.exists():
        raise FileNotFoundError(
            f"Không tìm thấy {EXE_PATH}. Hãy chạy `powershell -File source/build.ps1` trước!"
        )
    proc = subprocess.run(
        [str(EXE_PATH)] + args,
        capture_output=True,
        text=True,
        check=True,
    )
    return json.loads(proc.stdout)


def compute_hop_depths(n: int, root_id: int, edges: list[dict]) -> list[int]:
    adj = [[] for _ in range(n)]
    for e in edges:
        adj[e["u"]].append(e["v"])
        adj[e["v"]].append(e["u"])
    depth = [-1] * n
    if 0 <= root_id < n:
        depth[root_id] = 0
        q = deque([root_id])
        while q:
            u = q.popleft()
            for v in adj[u]:
                if depth[v] == -1:
                    depth[v] = depth[u] + 1
                    q.append(v)
    return depth


def build_3d_swarm_figure(drones, mst_edges, root_id=0, color_mode="hop",
                          extra_edges=None, failed_ids=None, title="Cây khung nhỏ nhất Đàn Drone 3D",
                          graph_edges=None, show_labels=False):
    n = len(drones)
    failed_set = set(failed_ids or [])
    depths = compute_hop_depths(n, root_id, mst_edges)

    # Tọa độ cạnh MST
    ex, ey, ez = [], [], []
    for e in mst_edges:
        u, v = drones[e["u"]], drones[e["v"]]
        ex += [u["x"], v["x"], None]
        ey += [u["y"], v["y"], None]
        ez += [u["z"], v["z"], None]

    traces = []
    # Các cạnh khả dụng chưa được chọn (vẽ mờ) và độ dài từng cạnh, dùng cho đồ thị nhỏ
    if graph_edges:
        chosen = {frozenset((e["u"], e["v"])) for e in mst_edges}
        rest = [e for e in graph_edges if frozenset((e["u"], e["v"])) not in chosen]
        gx, gy, gz = [], [], []
        for e in rest:
            u, v = drones[e["u"]], drones[e["v"]]
            gx += [u["x"], v["x"], None]
            gy += [u["y"], v["y"], None]
            gz += [u["z"], v["z"], None]
        traces.append(go.Scatter3d(
            x=gx, y=gy, z=gz,
            mode="lines",
            line=dict(color="#64748b", width=2),
            name=f"Cạnh chưa chọn ({len(rest)})",
            hoverinfo="none",
        ))
        if len(graph_edges) <= 15:
            # Đặt nhãn ở 40% chiều dài cạnh để hai đường chéo cắt nhau không đè nhãn
            pts = [(drones[e["u"]], drones[e["v"]], e) for e in graph_edges]
            traces.append(go.Scatter3d(
                x=[u["x"] + 0.4 * (v["x"] - u["x"]) for u, v, _ in pts],
                y=[u["y"] + 0.4 * (v["y"] - u["y"]) for u, v, _ in pts],
                z=[u["z"] + 0.4 * (v["z"] - u["z"]) for u, v, _ in pts],
                mode="text",
                text=[f"{e['d']:.2f}" for _, _, e in pts],
                textfont=dict(size=11, color=[
                    "#7dd3fc" if frozenset((e["u"], e["v"])) in chosen else "#94a3b8" for _, _, e in pts
                ]),
                hoverinfo="none",
                showlegend=False,
            ))

    traces.append(go.Scatter3d(
        x=ex, y=ey, z=ez,
        mode="lines",
        line=dict(color="#38bdf8", width=7) if graph_edges
        else dict(color="rgba(56, 189, 248, 0.72)", width=2.2),
        name="Liên kết MST",
        hoverinfo="none",
    ))

    if extra_edges:
        nx_, ny_, nz_ = [], [], []
        for e in extra_edges:
            u, v = drones[e["u"]], drones[e["v"]]
            nx_ += [u["x"], v["x"], None]
            ny_ += [u["y"], v["y"], None]
            nz_ += [u["z"], v["z"], None]
        traces.append(go.Scatter3d(
            x=nx_, y=ny_, z=nz_,
            mode="lines",
            line=dict(color="#22c55e", width=5.0),
            name="Cầu nối khôi phục mới",
            hoverinfo="none",
        ))

    # Drone thường (không phải root, không bị hỏng)
    normal = [d for d in drones if d["id"] != root_id and d["id"] not in failed_set]
    if color_mode == "battery":
        cvals = [d["battery"] * 100.0 for d in normal]
        cscale = "RdYlGn"
        cbar_title = "Pin (%)"
    elif color_mode == "cluster":
        cvals = [d["cluster"] for d in normal]
        cscale = "Turbo"
        cbar_title = "Cụm drone"
    else:
        cvals = [depths[d["id"]] for d in normal]
        cscale = "Viridis"
        cbar_title = "Số bước nhảy (Hop)"

    traces.append(go.Scatter3d(
        x=[d["x"] for d in normal],
        y=[d["y"] for d in normal],
        z=[d["z"] for d in normal],
        mode="markers",
        marker=dict(
            size=4.5 if n <= 600 else 2.8,
            color=cvals,
            colorscale=cscale,
            colorbar=dict(title=cbar_title, len=0.7),
            opacity=0.92,
        ),
        text=[
            f"Drone #{d['id']}<br>Pin: {d['battery']*100:.0f}%<br>Hop từ gốc: {depths[d['id']]}<br>Cụm: {d['cluster']}"
            for d in normal
        ],
        hoverinfo="text",
        name=f"Đàn drone ({len(normal)})",
    ))

    # Drone gốc (Master/Root Drone)
    rd = drones[root_id]
    traces.append(go.Scatter3d(
        x=[rd["x"]], y=[rd["y"]], z=[rd["z"]],
        mode="markers",
        marker=dict(size=10, color="#ef4444", symbol="diamond", line=dict(color="white", width=2)),
        text=[f"ROOT DRONE #{rd['id']}<br>Pin: {rd['battery']*100:.0f}%"],
        hoverinfo="text",
        name=f"Drone gốc (#{root_id})",
    ))

    if failed_set:
        fd = [d for d in drones if d["id"] in failed_set]
        traces.append(go.Scatter3d(
            x=[d["x"] for d in fd], y=[d["y"] for d in fd], z=[d["z"] for d in fd],
            mode="markers",
            marker=dict(size=7, color="#dc2626", symbol="x"),
            text=[f"DRONE HỎNG #{d['id']}" for d in fd],
            hoverinfo="text",
            name=f"Drone sự cố ({len(fd)})",
        ))

    if show_labels:
        traces.append(go.Scatter3d(
            x=[d["x"] for d in drones], y=[d["y"] for d in drones], z=[d["z"] for d in drones],
            mode="text",
            text=[f"<b>D{d['id']}</b>" for d in drones],
            textposition="top center",
            textfont=dict(size=15, color="white"),
            hoverinfo="none",
            showlegend=False,
        ))

    fig = go.Figure(data=traces)
    fig.update_layout(
        title=title,
        height=600,
        margin=dict(l=0, r=0, t=40, b=0),
        scene=dict(
            bgcolor="#0f172a",
            xaxis=dict(title="X (m)", backgroundcolor="#0f172a", gridcolor="#334155"),
            yaxis=dict(title="Y (m)", backgroundcolor="#0f172a", gridcolor="#334155"),
            zaxis=dict(title="Z (m)", backgroundcolor="#0f172a", gridcolor="#334155"),
            aspectmode="data",
        ),
        legend=dict(orientation="h", yanchor="bottom", y=0.01, xanchor="left", x=0.01),
    )
    return fig


def build_binomial_forest_figure(forest: list[dict]) -> go.Figure:
    """Vẽ trực quan Rừng Cây Nhị Thức B_0, B_1, B_2, ... từ JSON của C++."""
    if not forest:
        fig = go.Figure()
        fig.add_annotation(text="Binomial Heap rỗng (head[H] = NIL)", showarrow=False, font=dict(size=16))
        fig.update_layout(height=420, xaxis=dict(visible=False), yaxis=dict(visible=False))
        return fig

    nodes_xy = []
    edges_x, edges_y = [], []
    root_xs = []

    def layout_tree(node, x_start, depth):
        children = node.get("children", [])
        if not children:
            cx = x_start
            width = 1.0
        else:
            cur_x = x_start
            child_positions = []
            for ch in children:
                ch_cx, ch_w = layout_tree(ch, cur_x, depth + 1)
                child_positions.append((ch_cx, depth + 1))
                cur_x += ch_w
            cx = 0.5 * (child_positions[0][0] + child_positions[-1][0])
            width = cur_x - x_start
            for ch_cx, ch_d in child_positions:
                edges_x.extend([cx, ch_cx, None])
                edges_y.extend([-depth, -ch_d, None])

        key_str = "∞" if node["key"] == "inf" else f"{node['key']:.2f}"
        nodes_xy.append((cx, -depth, f"D{node['id']}<br>k={key_str}", node["degree"], depth == 0))
        return cx, max(width, 1.0)

    cursor_x = 0.0
    for tree in forest:
        rcx, w = layout_tree(tree, cursor_x, 0)
        root_xs.append((rcx, tree["degree"]))
        cursor_x += w + 1.2

    # Đường nối danh sách gốc (root-list)
    rx, ry = [], []
    for i in range(len(root_xs) - 1):
        rx.extend([root_xs[i][0], root_xs[i + 1][0], None])
        ry.extend([0, 0, None])

    fig = go.Figure()
    if rx:
        fig.add_trace(go.Scatter(
            x=rx, y=ry, mode="lines",
            line=dict(color="#ef4444", width=2.5, dash="dash"),
            name="Danh sách gốc (sibling)",
        ))
    fig.add_trace(go.Scatter(
        x=edges_x, y=edges_y, mode="lines",
        line=dict(color="#64748b", width=2.0),
        name="Liên kết cha-con",
    ))
    fig.add_trace(go.Scatter(
        x=[p[0] for p in nodes_xy],
        y=[p[1] for p in nodes_xy],
        mode="markers+text",
        marker=dict(
            size=34,
            color=["#2563eb" if p[4] else "#0ea5e9" for p in nodes_xy],
            line=dict(color="white", width=2),
        ),
        text=[p[2] for p in nodes_xy],
        textposition="middle center",
        textfont=dict(color="white", size=9.5),
        hovertext=[f"Bậc (degree) = {p[3]}" for p in nodes_xy],
        name="Nút Binomial Heap",
    ))

    for rcx, deg in root_xs:
        fig.add_annotation(
            x=rcx, y=0.55, text=f"<b>B<sub>{deg}</sub></b>",
            showarrow=False, font=dict(size=13, color="#dc2626"),
        )

    fig.update_layout(
        title="Cấu trúc nội tại của Binomial Heap H (Danh sách gốc tăng dần bậc)",
        height=440,
        margin=dict(l=15, r=15, t=45, b=15),
        xaxis=dict(visible=False),
        yaxis=dict(visible=False, range=[min(p[1] for p in nodes_xy) - 0.8, 1.0]),
        showlegend=True,
        legend=dict(orientation="h", y=-0.05),
    )
    return fig


def main():
    st.set_page_config(
        page_title="Drone Swarm MST — Binomial Heap",
        layout="wide",
        page_icon="🛸",
    )
    st.title("🛸 Ứng dụng Binomial Heap tìm Cây khung nhỏ nhất (MST) cho Đàn Drone")
    st.caption("Bài tập lớn Cao học — Cấu trúc dữ liệu & Thuật toán nâng cao | Lõi thuật toán C++14 + Giao diện 3D Python")

    tab1, tab2, tab3, tab4 = st.tabs([
        "1. Mô phỏng Đàn Drone 3D (Prim)",
        "2. Soi từng bước Binomial Heap",
        "3. Sáng tạo: Hợp nhất cụm (UNION) & Sự cố",
        "4. Kết quả Thực nghiệm & Lý thuyết",
    ])

    # ========================== TAB 1 ==========================
    with tab1:
        col_cfg, col_vis = st.columns([1, 3])
        with col_cfg:
            st.subheader("Cấu hình đàn drone")
            formation = st.selectbox(
                "Đội hình Drone Show",
                ["sphere", "helix", "grid3d", "multi_cluster", "random3d"],
                format_func=lambda x: {
                    "sphere": "Hình cầu 3D (Fibonacci Sphere)",
                    "helix": "Xoắn ốc kép 3D (Double Helix)",
                    "grid3d": "Khối lập phương 3D (Grid 3D)",
                    "multi_cluster": "Đa tiểu đội (Multi-Cluster)",
                    "random3d": "Ngẫu nhiên 3D (Random Swarm)",
                }[x],
            )
            n_drones = st.slider("Số lượng drone (|V|)", 50, 5000, 1000, step=50)
            algo = st.selectbox(
                "Thuật toán & Cấu trúc Heap",
                ["prim_binomial", "prim_binomial_cached", "prim_binary", "prim_fibonacci", "mst_mergeable_binomial"],
                format_func=lambda x: {
                    "prim_binomial": "Prim + Binomial Heap (Chuẩn Slide 9)",
                    "prim_binomial_cached": "Prim + Min-Cached Binomial Heap (O(1) Min)",
                    "prim_binary": "Prim + Indexed Binary Heap",
                    "prim_fibonacci": "Prim + Fibonacci Heap",
                    "mst_mergeable_binomial": "MST-Mergeable-Heap (Slide 38)",
                }[x],
            )
            weight_model = st.selectbox(
                "Mô hình trọng số liên kết w(u,v)",
                ["euclidean", "rf_pathloss", "energy_battery"],
                format_func=lambda x: {
                    "euclidean": "Khoảng cách Euclid d(u,v)",
                    "rf_pathloss": "Năng lượng RF d(u,v)² (Friis)",
                    "energy_battery": "Energy + Battery Aware (Phần IV)",
                }[x],
            )
            color_mode = st.radio("Tô màu drone theo", ["hop", "battery", "cluster"],
                                  format_func=lambda x: {"hop": "Số hop từ gốc", "battery": "Mức pin (%)", "cluster": "Tiểu đội"}[x])
            seed = st.number_input("Random Seed", value=42, step=1)
            run_btn = st.button("🚀 Chạy thuật toán (C++)", type="primary", use_container_width=True)

        with col_vis:
            if run_btn or "tab1_data" not in st.session_state:
                with st.spinner("Đang thực thi lõi C++..."):
                    st.session_state["tab1_data"] = run_cpp_cli([
                        "--mode", "demo",
                        "--formation", formation,
                        "--n", str(n_drones),
                        "--algo", algo,
                        "--weight", weight_model,
                        "--seed", str(int(seed)),
                    ])
            data = st.session_state["tab1_data"]
            k1, k2, k3, k4, k5 = st.columns(5)
            k1.metric("Số drone |V|", f"{data['num_vertices']:,}")
            k2.metric("Số cạnh |E|", f"{data['num_edges']:,}")
            k3.metric("Thời gian C++", f"{data['elapsed_ms']:.3f} ms")
            k4.metric("Tổng trọng số W(T)", f"{data['total_weight']:,.2f}")
            k5.metric("Max Hop / Max Deg", f"{data['max_hop_depth']} / {data['max_degree']}")

            fig = build_3d_swarm_figure(
                data["drones"], data["mst_edges"],
                root_id=data["root_id"], color_mode=color_mode,
                title=f"MST từ Drone gốc #{data['root_id']} ({data['algorithm']}, {data['weight_model']})",
            )
            st.plotly_chart(fig, use_container_width=True)

            st.markdown("**Thống kê thao tác nội tại của Heap:**")
            st.json(data["stats"])

    # ========================== TAB 2 ==========================
    with tab2:
        st.subheader("Trực quan hóa từng bước Prim + Cấu trúc Rừng Cây Nhị Thức (Binomial Forest)")
        c1, c2, c3 = st.columns([2, 1, 1])
        trace_src = c1.selectbox(
            "Chọn đồ thị minh họa",
            ["example6", "sphere", "random3d"],
            format_func=lambda x: {
                "example6": "Ví dụ chuẩn 6 drone trong Báo cáo (Phần I.5)",
                "sphere": "Đội hình cầu nhỏ 3D",
                "random3d": "Đàn nhỏ 3D ngẫu nhiên",
            }[x],
        )
        trace_n = c2.slider("Số drone (nếu không dùng example6)", 6, 16, 10)
        if c3.button("🔄 Sinh vết thực thi", use_container_width=True) or "trace_data" not in st.session_state:
            cmd = ["--mode", "trace", "--formation", trace_src, "--n", str(trace_n)]
            st.session_state["trace_data"] = run_cpp_cli(cmd)

        tdata = st.session_state["trace_data"]
        trace = tdata["trace"]
        step_idx = st.slider("Chọn bước thực thi Prim", 0, len(trace) - 1, 0)
        cur = trace[step_idx]

        if cur["step"] == 0:
            st.info(f"**Bước 0 (Khởi tạo):** Đã chèn toàn bộ {cur['heap_size']} drone vào Binomial Heap H với key[D0]=0 và key[v]=∞.")
        else:
            parent_label = "NIL (Gốc)" if cur["parent_u"] == -1 else f"D{cur['parent_u']}"
            decreased_label = cur["decreased"] if cur["decreased"] else "Không có"
            st.success(
                f"**Bước {cur['step']}:** `EXTRACT-MIN` rút **Drone D{cur['extracted_u']}** "
                f"(cha π = {parent_label}, "
                f"trọng số = {cur['edge_weight']:.3f}). "
                f"Gọi `DECREASE-KEY` cho láng giềng: {decreased_label}. "
                f"Kích thước Heap còn: **{cur['heap_size']}**."
            )

        left_col, right_col = st.columns([1.05, 1.15])
        with left_col:
            # Các cạnh MST đã thêm tính đến step_idx
            partial_edges = [
                {"u": trace[i]["parent_u"], "v": trace[i]["extracted_u"], "w": trace[i]["edge_weight"]}
                for i in range(1, step_idx + 1)
                if trace[i]["parent_u"] != -1
            ]
            fig_small = build_3d_swarm_figure(
                tdata["drones"], partial_edges, root_id=tdata["root_id"],
                color_mode="hop", title=f"Cây khung đang mở rộng (Bước {step_idx}/{len(trace)-1})",
                graph_edges=tdata.get("graph_edges"), show_labels=True,
            )
            fig_small.update_layout(
                height=480, uirevision="trace",  # giữ góc nhìn khi kéo sang bước khác
                scene_camera=dict(eye=dict(x=0.2, y=-1.25, z=2.0)),
            )
            fig_small.update_traces(marker_showscale=False, selector=dict(mode="markers"))
            st.caption(
                f"{tdata['num_vertices']} drone, {tdata['num_edges']} cạnh khả dụng. "
                f"Đã chọn {len(partial_edges)}/{tdata['num_vertices'] - 1} cạnh, "
                f"tổng trọng số hiện tại = {sum(e['w'] for e in partial_edges):.3f}"
            )
            st.plotly_chart(fig_small, use_container_width=True)

        with right_col:
            fig_forest = build_binomial_forest_figure(cur["forest"])
            st.plotly_chart(fig_forest, use_container_width=True)

    # ========================== TAB 3 ==========================
    with tab3:
        st.subheader("Phần IV (Tính sáng tạo): Hợp nhất Tiểu đội bằng UNION & Khôi phục Sự cố Động")
        sub_m, sub_f = st.columns(2)

        with sub_m:
            st.markdown("#### A. Hợp nhất nhiều tiểu đội Drone (`MST-Mergeable-Heap`, Slide 38)")
            m_n = st.slider("Tổng số drone đa cụm", 200, 3000, 1000, step=200)
            m_k = st.slider("Số tiểu đội cất cánh", 2, 10, 6)
            if st.button("⚡ Chạy Hợp nhất (Binomial vs Binary UNION)", type="primary"):
                st.session_state["merge_data"] = run_cpp_cli([
                    "--mode", "merge", "--n", str(m_n), "--clusters", str(m_k)
                ])
            if "merge_data" in st.session_state:
                md = st.session_state["merge_data"]
                mc1, mc2, mc3 = st.columns(3)
                mc1.metric("Binomial Heap (O(lg n))", f"{md['binomial_ms']:.2f} ms")
                mc2.metric("Binary Heap (Θ(n))", f"{md['binary_ms']:.2f} ms")
                mc3.metric("Tăng tốc (Speedup)", f"{md['speedup']:.1f}×")
                fig_m = build_3d_swarm_figure(
                    md["drones"], md["mst_edges"], root_id=0, color_mode="cluster",
                    title=f"Hợp nhất {md['num_clusters']} tiểu đội ({md['num_vertices']} drone)"
                )
                fig_m.update_layout(height=460)
                st.plotly_chart(fig_m, use_container_width=True)

        with sub_f:
            st.markdown("#### B. Tự phục hồi động khi Drone gặp sự cố (Fault Recovery)")
            f_n = st.slider("Số lượng drone kiểm thử sự cố", 100, 2000, 500, step=100)
            f_pct = st.slider("Tỉ lệ drone hỏng (%)", 1, 10, 3) / 100.0
            if st.button("🛠️ Giả lập Sự cố & Tái kết nối Cục bộ"):
                st.session_state["fault_data"] = run_cpp_cli([
                    "--mode", "fault", "--n", str(f_n), "--fail_pct", f"{f_pct:.3f}"
                ])
            if "fault_data" in st.session_state:
                fd = st.session_state["fault_data"]
                fc1, fc2, fc3 = st.columns(3)
                fc1.metric("Khôi phục cục bộ", f"{fd['local_repair_ms']:.3f} ms")
                fc2.metric("Chạy lại Prim toàn đàn", f"{fd['full_recompute_ms']:.3f} ms")
                fc3.metric("Cầu nối mới thêm", f"{fd['new_bridge_edges_added']} cạnh")
                fig_f = build_3d_swarm_figure(
                    fd["drones"], fd["repaired_edges"], root_id=0, color_mode="hop",
                    extra_edges=fd["new_edges"], failed_ids=fd["failed_ids"],
                    title=f"Khôi phục {fd['recovered_vertices']}/{fd['total_drones']-fd['failed_count']} drone sống sót"
                )
                fig_f.update_layout(height=460)
                st.plotly_chart(fig_f, use_container_width=True)

    # ========================== TAB 4 ==========================
    with tab4:
        st.subheader("Kết quả Thực nghiệm & Đối chứng Phân tích Lý thuyết (Phần III)")
        charts_dir = RESULTS_DIR / "charts"
        chart_files = [
            ("fig1_sparse_scaling.png", "Hình 1: Thời gian chạy Prim trên đàn drone 3D thưa (N = 100 → 10.000)"),
            ("fig2_theory_vs_empirical.png", "Hình 2: Đối chứng Thực nghiệm vs Lý thuyết O((|V|+|E|) lg|V|) và tỉ số chuẩn hóa c(N)"),
            ("fig3_density_impact.png", "Hình 3: Ảnh hưởng mật độ đồ thị (Thưa → Dày, Slide 4)"),
            ("fig4_union_advantage.png", "Hình 4: Ưu thế vượt trội của thao tác UNION trên Binomial Heap vs Binary Heap"),
            ("fig5_binomial_properties.png", "Hình 5: Kiểm chứng số cây tối đa ≤ ⌊lg N⌋ + 1 và chi phí trung bình của INSERT"),
            ("fig6_creativity_battery_fault.png", "Hình 6: Hiệu quả mô hình Energy-Battery Aware & Khôi phục sự cố động"),
        ]
        for fname, caption in chart_files:
            fpath = charts_dir / fname
            if fpath.exists():
                st.image(str(fpath), caption=caption, use_container_width=True)
            else:
                st.warning(f"Chưa tìm thấy {fpath}. Hãy chạy `drone_mst.exe --mode benchmark` và `analyze_benchmarks.py`.")

        exp1_csv = RESULTS_DIR / "exp1_sparse_scaling.csv"
        if exp1_csv.exists():
            with st.expander("Xem bảng dữ liệu chi tiết Thí nghiệm 1 (CSV)"):
                st.dataframe(pd.read_csv(exp1_csv), use_container_width=True)


if __name__ == "__main__":
    main()
