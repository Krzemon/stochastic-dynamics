#pragma once
 
#include <vector>
#include <cstddef>

namespace box_counting
{
    /**
     * @brief Skalowanie wszystkich kolumn wspólnym zakresem do [0, 1] (zachowuje proporcje geometryczne)
     * @note  Zbiór jednopunktowy (zakres 0) jest tylko przesuwany do zera
     */
    std::vector<std::vector<double>> normalize(const std::vector<std::vector<double>>& columns);

    /**
     * @brief Zwraca liczbe niepustych pudełek N(eps) dla każdego epsilons[i]
     * @note  columns[j][i] = j-ta współrzędna i-tego punktu
     */
    std::vector<size_t> count_boxes(const std::vector<std::vector<double>>& columns, const std::vector<double>& epsilons);

    /**
     * @brief Zwraca indeksy niepustych pudełek dla jednego epsilon (do wizualizacji)
     * @note  indeksy dotyczą danych znormalizowanych przez normalize()
     */
    std::vector<std::vector<long long>> occupied_boxes(const std::vector<std::vector<double>>& columns, double epsilon);
}
