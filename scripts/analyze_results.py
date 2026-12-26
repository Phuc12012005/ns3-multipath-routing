"""Aggregate existing ns-3 outputs. This program never launches a simulation."""
import argparse
from pathlib import Path
from statistics import NormalDist
from tempfile import TemporaryDirectory

import numpy as np
import pandas as pd

CASE = ["scenario", "config_id", "flows", "num_paths", "load_mbps"]
GROUP = CASE + ["algorithm"]
KEY = GROUP + ["seed", "run"]
METHODS = ("Dijkstra", "ECMP", "WCMP")
METRICS = ["throughput_mbps", "delay_ms", "pdr_pct", "jitter_ms", "jfi",
           "mlu_pct", "baseline_mbps", "recovery_ms"]
STATUS = ["recovered", "timeout", "uninterrupted", "no_baseline"]

# Two-sided Student t critical values, p=0.975, df=1..30.
T95 = [np.nan, 12.706, 4.303, 3.182, 2.776, 2.571, 2.447, 2.365, 2.306,
       2.262, 2.228, 2.201, 2.179, 2.160, 2.145, 2.131, 2.120, 2.110,
       2.101, 2.093, 2.086, 2.080, 2.074, 2.069, 2.064, 2.060, 2.056,
       2.052, 2.048, 2.045, 2.042]


def critical(n):
    df = n - 1
    if df < 1:
        return np.nan
    if df < len(T95):
        return T95[df]
    z = NormalDist().inv_cdf(0.975)
    return z + (z**3 + z)/(4*df) + (5*z**5 + 16*z**3 + 3*z)/(96*df**2)


def aggregate(frame, by, metrics):
    """Mean and 95% half-width per metric. Undefined measurements stay missing."""
    groups = frame.groupby(by, sort=True, observed=True)
    result = groups.size().to_frame("runs")
    for metric in metrics:
        values = groups[metric]
        count = values.count()
        result[metric] = values.mean()
        result[metric + "_n"] = count
        ci = values.std() * count.map(critical) / np.sqrt(count.where(count > 0))
        result[metric + "_ci95"] = ci.where(
            result.index.get_level_values("algorithm") != "Dijkstra")
    return result.reset_index()


def require(condition, folder, message):
    if not condition:
        raise ValueError(f"{folder}: {message}")


def read_table(folder, name, row):
    frame = pd.read_csv(folder / (name + ".csv"))
    require((frame[KEY] == row[KEY]).all().all(), folder, f"{name}: sai khóa run")
    return frame


def check_recovery(row, series, events, folder):
    require(events.event.tolist() == ["R1-R2_down_both", "S_recomputed"]
            and np.allclose(events.time_s, [50, 50.1]), folder, "sai log sự cố")
    rates = series.throughput_mbps.to_numpy()
    baseline = rates[400:500].mean()
    require(np.isclose(row.baseline_mbps, baseline), folder, "sai mốc RT")
    expected, ms = "no_baseline", np.nan
    if baseline > 0:
        hits = rates[500:] >= 0.90 * baseline - 1e-10
        starts = np.flatnonzero(hits[:-2] & hits[1:-1] & hits[2:])
        expected = "timeout"
        if starts.size:
            ms = int(starts[0]) * 100
            expected = "recovered" if ms else "uninterrupted"
    require(row.recovery_status == expected and np.isclose(row.recovery_ms, ms, equal_nan=True),
            folder, "RT không khớp chuỗi thời gian")


def read_run(folder, row):
    paths = read_table(folder, "paths", row)
    phases = read_table(folder, "phases", row)
    mapping = read_table(folder, "mapping", row)
    links = read_table(folder, "links", row)
    series = read_table(folder, "timeseries", row)
    events = read_table(folder, "events", row)
    failure = row.scenario == "S4"
    names = ["all", "pre", "gap", "post"] if failure else ["all"]
    require(phases.phase.tolist() == names and set(paths.phase) == set(names)
            and set(links.phase) == set(names), folder, "thiếu pha đo")
    require(row.tx == row.rx + row.lost and np.isclose(row.pdr_pct, 100*row.rx/row.tx),
            folder, "sai tổng gói hoặc PDR")
    require(len(series) == 1000 and np.allclose(series.time_s, np.arange(1000)/10)
            and np.allclose(series.throughput_mbps, series.rx_bytes*8/100000)
            and np.isclose(series.rx_bytes.sum()*8/97e6, row.throughput_mbps),
            folder, "sai cửa sổ thông lượng")
    require(set(mapping.phase) == set(names[1:] if failure else names), folder, "sai pha mapping")
    for phase in phases.itertuples():
        name = phase.phase
        p = paths[paths.phase == name].sort_values("path_id")
        link = links[links.phase == name]
        m = mapping if name == "all" else mapping[mapping.phase == name]
        assigned = m.groupby("path_id").bytes.sum().reindex(p.path_id, fill_value=0)
        require(p.path_id.tolist() == list(range(1, row.num_paths + 1))
                and np.array_equal(assigned, p.bytes) and p.bytes.sum() == phase.tx * 1052,
                folder, f"{name}: sai số byte theo đường")
        if not (failure and name == "all"):
            require(len(m) == row.flows and m.dst_port.nunique() == row.flows,
                    folder, f"{name}: thiếu hoặc trùng luồng")
        x = p.bytes / p.capacity_mbps
        active = row.num_paths - int(name == "post")
        jfi = x.sum()**2 / (active * (x*x).sum()) if x.sum() else np.nan
        require(np.isclose(phase.jfi, jfi, equal_nan=True)
                and np.allclose(p.share_pct, 100*p.bytes/p.bytes.sum(), equal_nan=True),
                folder, f"{name}: sai JFI hoặc PTD")
        require(len(link) == row.num_paths * 6 and link.utilization_pct.between(0, 100.000001).all()
                and np.isclose(link.utilization_pct.max(), phase.mlu_pct),
                folder, f"{name}: sai MLU")
    require(np.allclose(phases.iloc[0][["tx", "rx", "jfi", "mlu_pct"]].astype(float),
                        row[["tx", "rx", "jfi", "mlu_pct"]].astype(float)),
            folder, "summary khác pha all")
    if failure:
        check_recovery(row, series, events, folder)
        failed = links[(links.path_id == 1) & (links.hop == 2) & links.phase.isin(["gap", "post"])]
        order = mapping.pivot(index="dst_port", columns="phase", values="path_id")
        require(failed.bytes.sum() == 0 and (order.pre == order.gap).all()
                and (order.post != 1).all(), folder, "sai thời điểm chuyển tuyến S4")
    return paths, phases, series, mapping


def expected_cases(flows):
    for load in range(5, 71, 5):
        yield "S1", "P3", flows, 3, load
    for k in range(2, 6):
        yield "S2", f"P{k}", flows, k, 45
    for profile in ["H0", "H1", "H2", "H3", "H4", "H2-delay"]:
        yield "S3", profile, flows, 3, 45
    for load in (8, 15, 30, 45):
        yield "S4", "P3", flows, 3, load


def coverage(runs, target, scenario=None):
    observed = {key: group for key, group in runs.groupby(CASE)}
    cases = set(observed)
    for flows in runs.flows.unique():
        cases.update(case for case in expected_cases(flows) if not scenario or case[0] == scenario)
    for case in sorted(cases):
        group = observed.get(case, runs.iloc[:0])
        counts = {}
        pairs = {}
        for algorithm in METHODS:
            part = group[group.algorithm == algorithm]
            counts[algorithm] = len(part)
            pairs[algorithm] = set(zip(part.seed, part.run))
            if algorithm != "Dijkstra":
                require(part.seed.is_unique and part.run.is_unique, case,
                        f"{algorithm}: seed hoặc run bị lặp")
        matched = pairs["ECMP"] == pairs["WCMP"]
        complete = counts["Dijkstra"] == 1 and matched and counts["ECMP"] == target
        yield {**dict(zip(CASE, case)), **counts, "paired": matched, "complete": complete}


def comparison(metrics, distribution):
    """A row per measure and condition, with the three methods side by side."""
    measures = METRICS[:6]
    if (metrics.scenario == "S4").any():
        measures += ["baseline_mbps", "recovery_ms", *STATUS]
    overall = metrics.melt(id_vars=GROUP, value_vars=measures,
                           var_name="metric", value_name="value")
    overall = overall[overall.metric.isin(METRICS[:6]) | (overall.scenario == "S4")]
    shares = distribution[distribution.phase.isin(["all", "pre", "post"])].copy()
    shares["metric"] = "ptd_" + shares.phase + "_P" + shares.path_id.astype(str) + "_pct"
    shares["value"] = shares.share_pct
    values = pd.concat([overall, shares[GROUP + ["metric", "value"]]], ignore_index=True)
    wide = values.pivot(index=CASE + ["metric"], columns="algorithm", values="value")
    return wide.reindex(columns=list(METHODS)).reset_index()


def analyze(root, out, target, scenario=None):
    runs, paths, phases, series = [], [], [], []
    controls = {}
    for file in sorted(root.rglob("summary.csv")):
        if any(part.startswith(".pending-") for part in file.relative_to(root).parts):
            continue
        summary = pd.read_csv(file)
        if "scenario" not in summary.columns:
            print(f"Bỏ qua định dạng Dijkstra cũ ở {file}")
            continue
        require(len(summary) == 1, file, "cần đúng một dòng")
        row = summary.iloc[0]
        require(row.algorithm in METHODS, file, "thuật toán không hợp lệ")
        p, ph, times, mapping = read_run(file.parent, row)
        if row.scenario == "S3" and row.config_id == "H0" and row.algorithm != "Dijkstra":
            key = (row.flows, row.seed, row.run)
            fields = ["src", "dst", "protocol", "src_port", "dst_port", "path_id", "bytes"]
            control = mapping.sort_values("dst_port")[fields].reset_index(drop=True)
            if key in controls:
                require(control.equals(controls[key]), file, "H0 khác ánh xạ ECMP/WCMP")
            controls[key] = control
        runs.append(summary)
        paths.append(p)
        phases.append(ph)
        if row.scenario == "S4":
            series.append(times)
    require(runs, root, "không có kết quả định dạng mới")
    runs = pd.concat(runs, ignore_index=True)
    require(not runs.duplicated(KEY).any(), root, "trùng khóa thí nghiệm")
    matrix = pd.DataFrame(coverage(runs, target, scenario))
    if scenario:
        plan = pd.read_csv(root.parent / "plan.csv")
        require((runs.scenario == scenario).all() and matrix.complete.all()
                and sorted(map(tuple, runs[KEY].to_numpy())) == sorted(map(tuple, plan[KEY].to_numpy())),
                root, "kết quả không khớp kế hoạch chạy của kịch bản")
    # Only measured recoveries enter the conditional mean. Other statuses have counts.
    values = runs.copy()
    values.loc[values.recovery_status != "recovered", "recovery_ms"] = np.nan
    stats = aggregate(values, GROUP, METRICS)
    counts = runs.groupby(GROUP + ["recovery_status"]).size().unstack(fill_value=0)
    counts = counts.reindex(columns=STATUS, fill_value=0).reset_index()
    tables = {
        "runs": runs, "coverage": matrix, "metrics": stats.merge(counts, on=GROUP),
        "distribution": aggregate(pd.concat(paths, ignore_index=True),
                                  GROUP + ["phase", "path_id"], ["share_pct"]),
        "phase_metrics": aggregate(pd.concat(phases, ignore_index=True),
                                   GROUP + ["phase"], ["pdr_pct", "jfi", "mlu_pct"]),
    }
    if series:
        tables["timeline"] = aggregate(pd.concat(series, ignore_index=True),
                                       GROUP + ["time_s"], ["throughput_mbps"])
    tables["compare"] = comparison(tables["metrics"], tables["distribution"])
    require(not out.exists(), out, "thư mục kết quả đã tồn tại")
    out.parent.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=out.parent) as tmp:
        ready = Path(tmp) / "tables"
        ready.mkdir()
        for name, frame in tables.items():
            frame.to_csv(ready / (name + ".csv"), index=False, na_rep="N/A")
        ready.rename(out)
    planned = matrix[matrix.scenario != "check"]
    print(f"{len(runs)} run. Đủ bộ {planned.complete.sum()}/{len(planned)} cấu hình.")
    print(f"Bảng so sánh ba thuật toán ở {out / 'compare.csv'}")
    print(f"Xem {out / 'coverage.csv'} để kiểm tra các cặp seed và cấu hình còn thiếu.")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--input", type=Path, default=Path("results"))
    parser.add_argument("--output", type=Path, default=Path("analysis"))
    parser.add_argument("--target", type=int, default=20, help="Expected paired seeds per case")
    parser.add_argument("--scenario", choices=["S1", "S2", "S3", "S4"],
                        help="Verify all runs against the scenario plan next to the runs directory")
    args = parser.parse_args()
    if args.target < 1:
        parser.error("--target must be positive")
    analyze(args.input, args.output, args.target, args.scenario)
