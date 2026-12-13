from pathlib import Path
import numpy as np
from config.style import COLORS, plt, save_me, DATA_DIR

CASES = {
    "series5d_4750": ("punkt stały", 0.0),
    "series5d_6000": ("quasiperiodyczne", 1.5),
    "series5d_7500": ("periodyczne", 1.0),
    "series5d_8390": ("chaos", 2.05),
}


def plot_box_counting(data: np.ndarray, name: str, fit_range=(0.01, 0.5)):
    fit_min, fit_max = fit_range
    eps, N = data[:, 0], data[:, 1]
    mask = (eps >= fit_min) & (eps <= fit_max)

    if np.count_nonzero(mask) < 2:
        return None

    D, b = np.polyfit(np.log(1 / eps[mask]), np.log(N[mask]), 1)

    fig, ax = plt.subplots()
    ax.loglog(1 / eps, N, "o", color=COLORS[0], label="dane")

    x_fit = 1 / eps[mask]
    ax.loglog(x_fit, np.exp(b) * x_fit ** D, "-", color=COLORS[3], label=rf"$D = {D:.3f}$")

    ax.set_xlabel(r"$1/\varepsilon$")
    ax.set_ylabel(r"$N(\varepsilon)$")
    ax.set_title(name.replace("_", " "))
    ax.legend()
    ax.grid(True, which="both", alpha=0.3)

    save_me(f"{name}_box_counting.png", fig, subdirs="box_counting_series5d")

    return D


def plot_all_series5d():
    data_dir = DATA_DIR / "box_counting_verification"
    
    print("\nSeries 5D:")
    cases = [
        ("series5d_4750.dat", (0.01, 0.5)),
        ("series5d_6000.dat", (0.01, 0.5)),
        ("series5d_7500.dat", (0.01, 0.5)),
        ("series5d_8390.dat", (0.01, 0.5)),
    ]

    # cases = [
    #     ("series5d_4750.dat", (0.0001, 0.01)),
    #     ("series5d_6000.dat", (0.0001, 0.01)),
    #     ("series5d_7500.dat", (0.0001, 0.01)),
    #     ("series5d_8390.dat", (0.0001, 0.01)),
    # ]
    
    for filename, fit_range in cases:
        filepath = data_dir / filename
        if filepath.exists():
            data = np.loadtxt(filepath, skiprows=1)
            name = filename.replace(".dat", "")
            D = plot_box_counting(data, name, fit_range)
            case_name, D_th = CASES.get(name, ("", None))
            if D is not None and D_th is not None:
                print(f"  {name:20s} {case_name:20s} D_teoria={D_th:.3f}  D_obliczenie={D:.4f}")


if __name__ == "__main__":
    plot_all_series5d()
