from __future__ import annotations
import numpy as np
import pandas as pd


def preprocess(df: pd.DataFrame, lower_q: float = 0.01, upper_q: float = 0.99) -> np.ndarray:
    """Equivalent Pandas implementation: quantile clipping + per-column min-max."""
    if df.empty:
        raise ValueError("input must not be empty")
    if not 0.0 <= lower_q < upper_q <= 1.0:
        raise ValueError("quantiles must satisfy 0 <= lower_q < upper_q <= 1")
    values = df.to_numpy(dtype=np.float64, copy=True)
    if not np.isfinite(values).all():
        raise ValueError("input contains NaN or infinity")
    quantiles = df.quantile([lower_q, upper_q], interpolation="linear")
    clipped = df.clip(lower=quantiles.loc[lower_q], upper=quantiles.loc[upper_q], axis="columns")
    clipped = clipped.to_numpy(dtype=np.float64, copy=False)
    minimum = clipped.min(axis=0)
    span = clipped.max(axis=0) - minimum
    return np.divide(clipped - minimum, span, out=np.zeros_like(clipped), where=span != 0.0)
