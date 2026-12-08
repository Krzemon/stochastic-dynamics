from pathlib import Path
import numpy as np
import pandas as pd

from config.style import *


def plot_lorenz_3d(
        filename, sv,
        show_lines: bool = False,
        show_points: bool = True,
        show_start: bool = False,
        step=None, s=5, alpha=0.75):
    """Rysuje trajektorię atraktora Lorentza w 3D."""
    path = DATA_DIR / "systems" / filename
    df = pd.read_csv(path)

    if step is None:
        step = max(1, len(df) // 10000)

    sub = df.iloc[::step]

    fig = plt.figure(figsize=(12, 8), dpi=150)
    ax = fig.add_subplot(111, projection="3d")

    # Wyłączam przezroczyste panele osi dla czystszego wyglądu
    ax.xaxis.pane.fill = False
    ax.yaxis.pane.fill = False
    ax.zaxis.pane.fill = False
    ax.grid(True, linestyle="--", alpha=0.3)

    if show_lines:
        ax.plot(sub["x"], sub["y"], sub["z"], lw=0.85, alpha=alpha,
            color="#1f77b4", label="Trajektoria")
    if show_points:
        ax.scatter(sub["x"], sub["y"], sub["z"], s=s, alpha=min(1.0, alpha + 0.1),
            color="#8cafc6", edgecolors="none", depthshade=False, label="Punkty")
    if show_start:
        ax.scatter(df["x"].iloc[0], df["y"].iloc[0], df["z"].iloc[0], 
                color="crimson", s=36, depthshade=False, zorder=10, label="Start")

    ax.view_init(elev=22, azim=-60)
    ax.set_title(sv)
    ax.set_xlabel("x")
    ax.set_ylabel("y")
    ax.set_zlabel("z")
    plt.tight_layout()

    save_me(f"{sv}.png", fig, subdirs="systems")


def plot_lorenz_cases():
    """Rysuje wszystkie przypadki atraktora Lorentza."""
    for name in ["klasyczny", "rho60", "sigma16"]:
        plot_lorenz_3d(f"lorenz_{name}_traj.csv", name)


if __name__ == "__main__":
    plot_lorenz_cases()
