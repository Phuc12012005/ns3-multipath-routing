"""Render individual charts from analyze_results.py tables."""
import argparse
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np
import pandas as pd

METHODS = {"Dijkstra": ("#294663", "o"), "ECMP": ("#c45c21", "s"), "WCMP": ("#008374", "^")}
LABELS = {"throughput_mbps": "Thông lượng IP (Mbps)", "delay_ms": "Độ trễ (ms)",
          "jitter_ms": "Jitter (ms)", "pdr_pct": "PDR (%)", "jfi": "JFI",
          "mlu_pct": "MLU (%)", "share_pct": "PTD (%)", "recovery_ms": "RT (ms)"}
X_LABELS = {"load_mbps": "Tổng tải UDP (Mbps)", "num_paths": "Số đường",
            "config_id": "Cấu hình", "path_id": "Đường", "time_s": "Thời gian (s)"}


def chart(folder, title, frame, x, y, bars=False, zoom=False):
    if frame.empty:
        return
    fig, ax = plt.subplots(figsize=(10, 5.8), layout="constrained")
    ax.grid(axis="y", color="#dee5eb", linewidth=0.8)
    ax.set_axisbelow(True)
    ax.spines[["top", "right"]].set_visible(False)
    categories = sorted(frame[x].unique())
    locations = np.arange(len(categories))
    timeline = x == "time_s"
    notes = []
    for index, (method, (color, marker)) in enumerate(METHODS.items()):
        subset = frame[frame.algorithm == method]
        if subset.empty:
            continue
        data = subset.set_index(x).reindex(categories)
        if y == "recovery_ms":
            counts = []
            for load, row in data.dropna(subset=["runs"]).iterrows():
                counts.append(f"{load:g} Mbps  {int(row.timeout)}/{int(row.uninterrupted)}"
                              f"/{int(row.no_baseline)}")
            notes.append(method + "    " + "     ".join(counts))
        mean = data[y].to_numpy(float)
        ci = data[y + "_ci95"].to_numpy(float)
        if timeline:
            t = np.array(categories)
            ax.plot(t, mean, lw=1.4, label=method, color=color)
            ax.fill_between(t, mean-ci, mean+ci, color=color, alpha=0.14)
            continue
        xpos = locations + (index-1)*0.24 if bars else locations
        if bars:
            ax.bar(xpos, mean, width=0.22, color=color, label=method)
        else:
            ax.plot(xpos, mean, marker=marker, lw=1.8, color=color, label=method)
        valid = np.isfinite(ci)
        if valid.any():
            ax.errorbar(xpos[valid], mean[valid], yerr=ci[valid],
                        fmt="none", capsize=3, color=color if not bars else "#273640")
    if timeline:
        ax.axvline(50, ls="--", color="#992f38", label="Lỗi 50 s")
        ax.axvline(50.1, ls=":", color="#543790", label="Thông báo 50,1 s")
        ax.set_xlim((49, 52) if zoom else (0, 100))
    else:
        labels = [f"P{k}" for k in categories] if x == "path_id" else categories
        ax.set_xticks(locations, labels)
    ax.set_xlabel(X_LABELS[x])
    ax.set_ylabel(LABELS[y])
    ax.set_title(title, loc="left", fontweight="bold", pad=12)
    ax.legend(loc="best", ncol=2 if timeline else 1, framealpha=0.9)
    if notes:
        ax.set_ylim(bottom=0, top=None if frame[y].notna().any() else 1)
        if not frame[y].notna().any():
            ax.text(0.5, 0.5, "Không có lần phục hồi có RT dương", ha="center",
                    transform=ax.transAxes)
        ax.text(0, -0.18, "Số lần timeout / không gián đoạn / thiếu mốc\n" + "\n".join(notes),
                transform=ax.transAxes, va="top", fontsize=9)
    name = title.split(" · ")[0] + "_" + y + ("_zoom" if zoom else "")
    fig.savefig(folder / (name + ".png"), dpi=160)
    plt.close(fig)


def render(root, out):
    metrics = pd.read_csv(root / "metrics.csv")
    paths = pd.read_csv(root / "distribution.csv")
    timeline = (pd.read_csv(root / "timeline.csv") if (root / "timeline.csv").exists()
                else pd.DataFrame())
    out.mkdir(parents=True, exist_ok=False)
    for flows, group in metrics.groupby("flows"):
        folder = out / f"flows-{flows}"
        folder.mkdir()
        for scenario, x, ys in [
            ("S1", "load_mbps", ["throughput_mbps", "delay_ms", "pdr_pct", "jitter_ms", "mlu_pct"]),
            ("S2", "num_paths", ["throughput_mbps", "jfi", "mlu_pct", "pdr_pct"]),
            ("S3", "config_id", ["throughput_mbps", "jfi", "mlu_pct", "pdr_pct"]),
            ("S4", "load_mbps", ["recovery_ms", "pdr_pct", "mlu_pct"]),
        ]:
            part = group[group.scenario == scenario]
            for y in ys:
                chart(folder, f"{scenario} · {LABELS[y]}", part[part.config_id != "H2-delay"],
                      x, y, bars=scenario == "S4")
        if (group.config_id == "H2-delay").any():
            comparison = group[group.config_id.isin(["H2", "H2-delay"])]
            for y in ["throughput_mbps", "delay_ms", "jitter_ms"]:
                chart(folder, f"S3-delay · {LABELS[y]}", comparison, "config_id", y, bars=True)
        selected = paths[(paths.flows == flows) & paths.scenario.isin(["S2", "S3", "S4"])]
        for (scenario, config, load, phase), part in selected.groupby(
                ["scenario", "config_id", "load_mbps", "phase"]):
            if phase not in (["pre", "post"] if scenario == "S4" else ["all"]):
                continue
            label = f"{scenario}-{config}-{load:g}Mbps-{phase}"
            chart(folder, f"{label} · Phân phối lưu lượng", part, "path_id", "share_pct", bars=True)
        if not timeline.empty:
            for load, part in timeline[timeline.flows == flows].groupby("load_mbps"):
                for zoom in (False, True):
                    chart(folder, f"S4-{load:g}Mbps · Thông lượng theo thời gian",
                          part, "time_s", "throughput_mbps", zoom=zoom)
    print(f"Đã xuất {len(list(out.rglob('*.png')))} biểu đồ vào {out}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--input", type=Path, default=Path("analysis"))
    parser.add_argument("--output", type=Path, default=Path("figures"))
    args = parser.parse_args()
    render(args.input, args.output)
