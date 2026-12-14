import numpy as np
from config.style import COLORS, plt, save_me, DATA_DIR


CASES = {
    4750: (0.01, 1/3),
    6000: (0.05, 1/3),
    7500: (0.01, 1/3),
    8390: (0.05, 1/3),
}

LENGTHS = [100, 1000, 10000, 50000, 150000]
# LENGTHS = [100]


def plot_box_counting(data, param, n, fit_range):
    eps, N = data[:, 0], data[:, 1]
    fit_min, fit_max = fit_range

    x = 1 / eps
    mask = (eps >= fit_min) & (eps <= fit_max)
    D, b = np.polyfit(np.log(x[mask]), np.log(N[mask]), 1)

    fig, ax = plt.subplots()
    ax.loglog(x, N, "o", color=COLORS[0], label="dane")
    x_fit = np.geomspace(x.min(), x.max(), 200)
    ax.loglog(x_fit, np.exp(b) * x_fit**D, "-", color=COLORS[3], label=rf"$D = {D:.3f}$")
    ax.axvline(1 / fit_max, color=COLORS[1], linestyle="--", label="zakres regresji")
    ax.axvline(1 / fit_min, color=COLORS[1], linestyle="--")
    ax.set_xlabel(r"$1/\varepsilon$")
    ax.set_ylabel(r"$N(\varepsilon)$")
    ax.set_title(f"<{param}> ostatnie {n} punktów")
    ax.legend(loc="lower right", frameon=True, framealpha=0.8, bbox_to_anchor=(1.0, 0.05))
    ax.grid(True, which="both", alpha=0.2)
    save_me(f"{param}_last_{n}.png", fig, subdirs="box_counting")

    return D


def plot_all_series5d():
    data_dir = DATA_DIR / "box_counting"

    for param, fit_range in CASES.items():
        for n in LENGTHS:
            filepath = data_dir / f"series5d_{param / 1000:.5f}_{n}.dat"
            data = np.loadtxt(filepath, ndmin=2)
            D = plot_box_counting(data, param, n, fit_range)
            if D is not None:
                print(f"  n={n:6d}  D={D:.4f}")


if __name__ == "__main__":
    plot_all_series5d()