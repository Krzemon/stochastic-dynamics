from pathlib import Path

import numpy as np

from config.style import COLORS, plt, save_me


def plot_box_counting(data: np.ndarray, name: str, fit_range=(0.005, 0.4)):
    fit_min, fit_max = fit_range
    eps, N = data[:, 0], data[:, 1]

    mask = (eps >= fit_min) & (eps <= fit_max)

    if np.count_nonzero(mask) < 2:
        print(f"{name}: za mało punktów do dopasowania")
        return None

    D, b = np.polyfit(np.log(1 / eps[mask]), np.log(N[mask]), 1)

    fig, ax = plt.subplots()
    ax.loglog(1 / eps, N, "o", color=COLORS[0], label="dane")

    x_fit = 1 / eps[mask]
    ax.loglog(
        x_fit,
        np.exp(b) * x_fit ** D,
        "-",
        color=COLORS[3],
        label=rf"dopasowanie, $D = {D:.3f}$"
    )

    ax.set_xlabel(r"$1/\varepsilon$")
    ax.set_ylabel(r"$N(\varepsilon)$")
    ax.set_title(name.replace("_", r"\_"))
    ax.legend()
    ax.grid(True, which="both", alpha=0.3)

    save_me(f"{name}_box_counting.png", fig, subdirs="box_counting")

    print(f"{name}: D = {D:.10f}")
    return D


def plot_box_counting_batch(files, fit_ranges, skip_lines=0):
    if len(files) != len(fit_ranges):
        raise ValueError("Liczba plików musi być równa liczbie zakresów dopasowania.")

    dimensions = {}

    for file, fit_range in zip(files, fit_ranges):
        file = Path(file)
        data = np.loadtxt(file, skiprows=skip_lines)
        if data.size == 0:
            print(f"{file.stem}: plik pusty lub za dużo pominiętych linii")
            continue
        D = plot_box_counting(data, file.stem, fit_range)

        if D is not None:
            dimensions[file.stem] = D

    return dimensions