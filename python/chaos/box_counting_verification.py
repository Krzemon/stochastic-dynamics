from pathlib import Path
import numpy as np

from config.style import COLORS, plt, save_me, DATA_DIR


# Teoretyczne wymiary fraktalne
# D = 0.0: punkt (wymiar topologiczny)
# D = 1.0: krzywe gładkie (odcinek, okrąg, helisa, sinus)
# D ≈ 2.05: atraktor Lorentza (Grassberger-Procaccia 1983)
# Źródła:
#   - Hausdorff dimension: https://en.wikipedia.org/wiki/Hausdorff_dimension
#   - Grassberger-Procaccia: https://journals.aps.org/prl/abstract/10.1103/PhysRevLett.50.346
THEORETICAL = {
    "1d_point": 0.0,
    "1d_segment": 1.0,
    "1d_sine": 1.0,
    "2d_point": 0.0,
    "2d_segment": 1.0,
    "2d_circle": 1.0,
    "2d_spiral": 1.0,
    "3d_point": 0.0,
    "3d_segment": 1.0,
    "3d_helix": 1.0,
    "3d_lorenz": 2.05,
}


def plot_box_counting_on_ax(data, name, color, ax, fit_range=(0.01, 0.3)):
    """Rysuje box counting na podanym axis."""
    eps, N = data[:, 0], data[:, 1]
    mask = (eps >= fit_range[0]) & (eps <= fit_range[1])
    
    if np.sum(mask) < 2:
        return None, None
    
    D, b = np.polyfit(np.log(1/eps[mask]), np.log(N[mask]), 1)
    
    ax.loglog(1/eps, N, "o", color=color, label="dane")
    
    x_fit = 1/eps[mask]
    ax.loglog(x_fit, np.exp(b) * x_fit**D, "-", color=COLORS[3], 
             linewidth=2.5, label=rf"$D = {D:.3f}$")
    
    D_th = THEORETICAL.get(name, None)
    if D_th is not None:
        ax.set_title(f"{name.replace('_', ' ')} | $D_{{th}} = {D_th}$")
    else:
        ax.set_title(name.replace("_", " "))
    
    ax.set_xlabel(r"$1/\varepsilon$")
    ax.set_ylabel(r"$N(\varepsilon)$")
    ax.grid(True, which="both", alpha=0.3)
    ax.legend()
    
    return D, D_th


def plot_box_counting_verification():
    """Rysuje weryfikację box counting dla 1D, 2D, 3D."""
    data_dir = DATA_DIR / "box_counting_verification"
    
    cases_1d = [
        ("1d_point.dat", COLORS[0]),
        ("1d_segment.dat", COLORS[0]),
        ("1d_sine.dat", COLORS[0]),
    ]
    
    cases_2d = [
        ("2d_point.dat", COLORS[1]),
        ("2d_segment.dat", COLORS[1]),
        ("2d_circle.dat", COLORS[1]),
        ("2d_spiral.dat", COLORS[1]),
    ]
    
    cases_3d = [
        ("3d_point.dat", COLORS[2]),
        ("3d_segment.dat", COLORS[2]),
        ("3d_helix.dat", COLORS[2]),
        ("3d_lorenz.dat", COLORS[2]),
    ]
    
    print("\n" + "="*70)
    print("BOX COUNTING VERIFICATION")
    print("="*70)
    
    # 1D
    print("\n1D Cases:")
    print("-" * 70)
    fig, axes = plt.subplots(1, 3, figsize=(15, 4))
    for idx, (filename, color) in enumerate(cases_1d):
        filepath = data_dir / filename
        if filepath.exists():
            data = np.loadtxt(filepath, skiprows=2)
            name = filename.replace(".dat", "")
            D_meas, D_th = plot_box_counting_on_ax(data, name, color, axes[idx])
            if D_meas is not None and D_th is not None:
                print(f"{name:20s} | D_th = {D_th:.3f} | D_meas = {D_meas:.4f}")
    plt.tight_layout()
    save_me("box_counting_1d_verification.png", fig, "box_counting_verification")
    
    # 2D
    print("\n2D Cases:")
    print("-" * 70)
    fig, axes = plt.subplots(2, 2, figsize=(12, 10))
    axes = axes.flatten()
    for idx, (filename, color) in enumerate(cases_2d):
        filepath = data_dir / filename
        if filepath.exists():
            data = np.loadtxt(filepath, skiprows=2)
            name = filename.replace(".dat", "")
            D_meas, D_th = plot_box_counting_on_ax(data, name, color, axes[idx])
            if D_meas is not None and D_th is not None:
                print(f"{name:20s} | D_th = {D_th:.3f} | D_meas = {D_meas:.4f}")
    plt.tight_layout()
    save_me("box_counting_2d_verification.png", fig, "box_counting_verification")
    
    # 3D
    print("\n3D Cases:")
    print("-" * 70)
    fig, axes = plt.subplots(2, 2, figsize=(12, 10))
    axes = axes.flatten()
    for idx, (filename, color) in enumerate(cases_3d):
        filepath = data_dir / filename
        if filepath.exists():
            data = np.loadtxt(filepath, skiprows=2)
            name = filename.replace(".dat", "")
            D_meas, D_th = plot_box_counting_on_ax(data, name, color, axes[idx])
            if D_meas is not None and D_th is not None:
                print(f"{name:20s} | D_th = {D_th:.3f} | D_meas = {D_meas:.4f}")
    plt.tight_layout()
    save_me("box_counting_3d_verification.png", fig, "box_counting_verification")
    
    print("\n" + "="*70)


def plot_box_counting_summary():
    """Podsumowanie: wszystkie wymiary na jednym wykresie."""
    data_dir = DATA_DIR / "box_counting_verification"
    
    cases = [
        ("1d_point.dat", "1D: Punkt", COLORS[0], "o"),
        ("1d_segment.dat", "1D: Odcinek", COLORS[0], "s"),
        ("1d_sine.dat", "1D: Sinus", COLORS[0], "^"),
        ("2d_point.dat", "2D: Punkt", COLORS[1], "o"),
        ("2d_segment.dat", "2D: Odcinek", COLORS[1], "s"),
        ("2d_circle.dat", "2D: Koło", COLORS[1], "^"),
        ("2d_spiral.dat", "2D: Spirala", COLORS[1], "v"),
        ("3d_point.dat", "3D: Punkt", COLORS[2], "o"),
        ("3d_segment.dat", "3D: Odcinek", COLORS[2], "s"),
        ("3d_helix.dat", "3D: Helisa", COLORS[2], "^"),
        ("3d_lorenz.dat", "3D: Lorenz", COLORS[2], "v"),
    ]
    
    fig, ax = plt.subplots(figsize=(10, 7))
    
    for filename, label, color, marker in cases:
        filepath = data_dir / filename
        if filepath.exists():
            data = np.loadtxt(filepath, skiprows=2)
            eps = data[:, 0]
            N = data[:, 1]
            ax.loglog(1/eps, N, marker=marker, color=color, linewidth=1.5, 
                     markersize=5, label=label, alpha=0.7)
    
    ax.set_xlabel(r"$1/\varepsilon$", fontsize=18)
    ax.set_ylabel(r"$N(\varepsilon)$", fontsize=18)
    ax.set_title(r"\textbf{Weryfikacja Box Counting: Wymiary i Kształty}", fontsize=20)
    ax.grid(True, which="both", alpha=0.3)
    ax.legend(loc="best", ncol=2, fontsize=11)
    
    plt.tight_layout()
    save_me("box_counting_summary.png", fig, "box_counting_verification")


if __name__ == "__main__":
    plot_box_counting_verification()
    plot_box_counting_summary()
