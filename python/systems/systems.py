from pathlib import Path
import numpy as np
from config.style import DATA_DIR

THEORETICAL = {
    "1d_punkt": 0.0,
    "1d_odcinek": 1.0,
    "1d_sinus": 1.0,
    "2d_punkt": 0.0,
    "2d_odcinek": 1.0,
    "2d_kolo": 1.0,
    "2d_spirala": 1.0,
    "lorenz_rho28": 2.05,
    "lorenz_rho40": 2.05,
    "lorenz_rho50": 2.05,
    "logistic_r35": 1.0,
    "logistic_r39": 1.0,
    "logistic_r40": 1.0,
}


def compute_dimension(data, fit_range=(0.005, 0.4)):
    fit_min, fit_max = fit_range
    eps, N = data[:, 0], data[:, 1]
    mask = (eps >= fit_min) & (eps <= fit_max)

    if np.count_nonzero(mask) < 2:
        return None

    D, _ = np.polyfit(np.log(1 / eps[mask]), np.log(N[mask]), 1)
    return D


def plot_all_systems():
    data_dir = DATA_DIR / "box_counting_verification"
    
    print("\n1D:")
    cases_1d = [("1d_punkt.dat", (0.01, 0.3)), ("1d_odcinek.dat", (0.01, 0.3)), ("1d_sinus.dat", (0.01, 0.3))]
    for filename, fit_range in cases_1d:
        filepath = data_dir / filename
        if filepath.exists():
            data = np.loadtxt(filepath, skiprows=1)
            name = filename.replace(".dat", "")
            D = compute_dimension(data, fit_range)
            D_th = THEORETICAL.get(name, None)
            if D is not None and D_th is not None:
                print(f"  {name:20s} D_teoria={D_th:.3f}  D_obliczenie={D:.4f}")
    
    print("\n2D:")
    cases_2d = [("2d_punkt.dat", (0.01, 0.3)), ("2d_odcinek.dat", (0.01, 0.3)), ("2d_kolo.dat", (0.01, 0.3)), ("2d_spirala.dat", (0.01, 0.3))]
    for filename, fit_range in cases_2d:
        filepath = data_dir / filename
        if filepath.exists():
            data = np.loadtxt(filepath, skiprows=1)
            name = filename.replace(".dat", "")
            D = compute_dimension(data, fit_range)
            D_th = THEORETICAL.get(name, None)
            if D is not None and D_th is not None:
                print(f"  {name:20s} D_teoria={D_th:.3f}  D_obliczenie={D:.4f}")
    
    print("\nLorenz:")
    cases_lorenz = [("lorenz_rho28.dat", (0.005, 0.4)), ("lorenz_rho40.dat", (0.005, 0.4)), ("lorenz_rho50.dat", (0.005, 0.4))]
    for filename, fit_range in cases_lorenz:
        filepath = data_dir / filename
        if filepath.exists():
            data = np.loadtxt(filepath, skiprows=1)
            name = filename.replace(".dat", "")
            D = compute_dimension(data, fit_range)
            D_th = THEORETICAL.get(name, None)
            if D is not None and D_th is not None:
                print(f"  {name:20s} D_teoria={D_th:.3f}  D_obliczenie={D:.4f}")
    
    print("\nLogistic:")
    cases_logistic = [("logistic_r35.dat", (0.01, 0.3)), ("logistic_r39.dat", (0.01, 0.3)), ("logistic_r40.dat", (0.01, 0.3))]
    for filename, fit_range in cases_logistic:
        filepath = data_dir / filename
        if filepath.exists():
            data = np.loadtxt(filepath, skiprows=1)
            name = filename.replace(".dat", "")
            D = compute_dimension(data, fit_range)
            D_th = THEORETICAL.get(name, None)
            if D is not None and D_th is not None:
                print(f"  {name:20s} D_teoria={D_th:.3f}  D_obliczenie={D:.4f}")


if __name__ == "__main__":
    plot_all_systems()
