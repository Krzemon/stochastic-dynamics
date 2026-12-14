#pragma once
 
#include <vector>
#include <cstddef>

namespace box_counting
{

    /**
     * @brief Zwraca wektor epsilons do obliczeń N(eps)
     * @note  columns[j][i] = j-ta współrzędna i-tego punktu
     */
    // std::vector<double> make_epsilons(
    //     const std::vector<std::vector<double>>& data,
    //     size_t n_scales = 30,
    //     double eps_max = 0.5,
    //     double min_step_factor = 10.0);

    /**
     * @brief Zwraca liczbe niepustych pudełek N(eps) dla każdego epsilons[i]
     */
    std::vector<size_t> count_boxes(
        const std::vector<std::vector<double>>& data,
        const std::vector<double>& epsilons);



}
