import numpy as np
from pathlib import Path

from config.style import DATA_DIR

def read_text_fast(filename, skip_rows=0, subdirs=""):
    """Szybki odczyt tekstu za pomocą NumPy."""
    filepath = DATA_DIR / subdirs / filename
    return np.loadtxt(filepath, skiprows=skip_rows, ndmin=2)


def read_text_stream(filename, skip_rows=0, subdirs=""):
    """Odczyt tekstu wiersz po wierszu."""
    filepath = DATA_DIR / subdirs / filename
    data = []

    with open(filepath, "r") as f:
        for i, line in enumerate(f):
            if i < skip_rows:
                continue

            row = np.fromstring(line, sep=" ")

            if row.size > 0:
                data.append(row)

    return np.array(data)


def read_binary(filename, subdirs=""):
    """Odczyt danych binarnych zapisanych przez C++."""
    filepath = DATA_DIR / subdirs / filename
    meta_path = filepath.with_suffix(".meta")

    with open(meta_path, "r") as f:
        rows = int(f.readline().split("=")[1])
        cols = int(f.readline().split("=")[1])
        names = f.readline().split()

    data = np.fromfile(filepath, dtype=np.float64)
    data = data.reshape(rows, cols)

    return data, names