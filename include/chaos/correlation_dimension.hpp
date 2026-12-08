#pragma once

#include <vector>
#include <cstddef>

namespace correlation_dimension
{
    /**
     * @brief Skalowanie wszystkich kolumn wspólnym zakresem do [0, 1]
     */
    std::vector<std::vector<double>> normalize(const std::vector<std::vector<double>>& columns);

    /**
     * @brief Kwadrat odległości euklidesowej między punktami i oraz j
     * @note  columns[k][i] = k-ta współrzędna i-tego punktu
     */
    double squared_distance(const std::vector<std::vector<double>>& columns, size_t i, size_t j);

    /**
     * @brief Zwraca całkę korelacyjną C(l) dla każdego epsilons[i]
     * @note  C(l) = #{(i<j): |X_i - X_j| < l} / #{(i<j)}
     *        theiler_window: pary z |i-j| <= theiler_window są pomijane (korelacje czasowe)
     */
    std::vector<double> correlation_integral(const std::vector<std::vector<double>>& columns,
                                             const std::vector<double>& epsilons,
                                             size_t theiler_window = 0);

    /**
     * @brief Nachylenie regresji liniowej log(values) vs log(epsilons)
     * @note  Dla C(l) daje wykładnik korelacyjny ν; pomijane są punkty z values <= 0
     */
    double estimate_exponent(const std::vector<double>& epsilons, const std::vector<double>& values);

    /**
     * @brief Rekonstrukcja opóźnieniowa: wektory (x_i, x_{i+tau}, ..., x_{i+(d-1)tau})
     * @note  zwraca kolumny: result[k][i] = series[i + k*tau]
     */
    std::vector<std::vector<double>> delay_embedding(const std::vector<double>& series, size_t dimension, size_t tau);
}
