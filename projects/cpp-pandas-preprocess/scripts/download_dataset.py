from pathlib import Path
from urllib.request import urlopen

URL = "https://archive.ics.uci.edu/ml/machine-learning-databases/adult/adult.data"
OUT = Path(__file__).resolve().parents[1] / "data" / "adult.data"
OUT.parent.mkdir(parents=True, exist_ok=True)
if not OUT.exists():
    with urlopen(URL, timeout=60) as response:
        OUT.write_bytes(response.read())
print(f"Dataset: {OUT} ({OUT.stat().st_size} bytes)")
