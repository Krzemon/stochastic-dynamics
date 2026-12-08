from pathlib import Path
import numpy as np

from config.style import *


def plot_logistic(filename, title=None):
    """Rysuje trajektorię mapy logistycznej."""
    path = DATA_DIR / "systems" / filename
    x = np.loadtxt(path)
    x = x[-100:]

    fig, ax = plt.subplots(figsize=(12, 5))
    ax.plot(np.arange(len(x)), x, color=COLORS[0], linewidth=1.2)

    ax.set_title(title or r"\textbf{Mapa logistyczna}")
    ax.set_xlabel(r"Ostatnie Iteracje")
    ax.set_ylabel(r"$x_n$")
    ax.set_ylim(0.95 * x.min(), 1.05 * x.max())
    ax.grid(True, alpha=0.25)

    save_me(filename.replace("_traj.out", ".png"), fig, "systems")


def plot_logistic_cases():
    """Rysuje wszystkie przypadki mapy logistycznej."""
    for name in ["r32", "r35", "r39"]:
        plot_logistic(f"logistic_{name}_traj.out", name)


if __name__ == "__main__":
    plot_logistic_cases()
