"""
Wizualizacja systemów dynamicznych.
Każdy system ma osobny plik.
"""

from systems.lorenz import plot_lorenz_cases
from systems.logistic import plot_logistic_cases


def plot_all_systems():
    """Rysuje wszystkie systemy dynamiczne."""
    print("[INFO] Rysowanie atraktora Lorentza...")
    plot_lorenz_cases()
    
    print("[INFO] Rysowanie mapy logistycznej...")
    plot_logistic_cases()
    
    print("[SUCCESS] Wszystkie systemy narysowane!")


if __name__ == "__main__":
    plot_all_systems()
