from __future__ import annotations
import argparse, json, platform, statistics, sys, time
from pathlib import Path
import numpy as np
import pandas as pd

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "python"))
sys.path.insert(0, str(ROOT))
from pandas_preprocess import preprocess as pandas_preprocess
import cpp_preprocess

COLUMNS = ["age", "fnlwgt", "education_num", "capital_gain", "capital_loss", "hours_per_week"]

def load_data() -> pd.DataFrame:
    path = ROOT / "data" / "adult.data"
    names = ["age", "workclass", "fnlwgt", "education", "education_num", "marital_status", "occupation", "relationship", "race", "sex", "capital_gain", "capital_loss", "hours_per_week", "native_country", "income"]
    df = pd.read_csv(path, names=names, skipinitialspace=True, na_values="?")
    return df[COLUMNS].dropna().reset_index(drop=True)

def timed(fn, arg, warmups, repeats):
    for _ in range(warmups): fn(arg)
    times = []
    for _ in range(repeats):
        start = time.perf_counter_ns(); result = fn(arg); end = time.perf_counter_ns()
        times.append((end - start) / 1e6)
    return result, times

def main():
    p = argparse.ArgumentParser()
    p.add_argument("--repeats", type=int, default=15)
    p.add_argument("--warmups", type=int, default=3)
    args = p.parse_args()
    df = load_data()
    arr = df.to_numpy(dtype=np.float64, copy=True)
    py_result, py_times = timed(pandas_preprocess, df, args.warmups, args.repeats)
    cpp_result, cpp_times = timed(cpp_preprocess.preprocess, arr, args.warmups, args.repeats)
    max_abs_error = float(np.max(np.abs(py_result - cpp_result)))
    py_med, cpp_med = statistics.median(py_times), statistics.median(cpp_times)
    report = {
        "dataset": "UCI Adult (adult.data)", "rows": int(len(df)), "columns": COLUMNS,
        "quantiles": [0.01, 0.99], "repeats": args.repeats, "warmups": args.warmups,
        "python_pandas_ms": py_times, "cpp_pybind11_ms": cpp_times,
        "python_median_ms": py_med, "cpp_median_ms": cpp_med,
        "speedup_x": py_med / cpp_med, "max_absolute_error": max_abs_error,
        "platform": platform.platform(), "python": sys.version,
    }
    out = ROOT / "results" / "benchmark.json"; out.parent.mkdir(exist_ok=True)
    out.write_text(json.dumps(report, indent=2), encoding="utf-8")
    print(json.dumps(report, indent=2))

if __name__ == "__main__": main()
