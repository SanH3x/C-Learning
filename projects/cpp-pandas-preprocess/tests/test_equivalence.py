import sys
from pathlib import Path
import numpy as np
import pandas as pd
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "python"))
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from pandas_preprocess import preprocess as pandas_preprocess
import cpp_preprocess

def test_equivalence():
    rng = np.random.default_rng(42)
    x = rng.lognormal(size=(1000, 6)).astype(np.float64)
    x[0, 0] = 1e9
    expected = pandas_preprocess(pd.DataFrame(x))
    actual = cpp_preprocess.preprocess(x)
    np.testing.assert_allclose(actual, expected, rtol=1e-12, atol=1e-12)
