#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>

#include "config.hpp"
#include "math_utils.hpp"
#include "chaos/box_counting.hpp"

namespace series_5d
{
    /// @brief BOX COUNTING
    void calc_box_counting(const std::string& filename)
    {
        const std::string param = extract_param(filename);
        if (param.empty()) 
            {std::cerr << "Nieoczekiwany format nazwy pliku: " << filename << "\n"; return;}

        std::vector<std::vector<double>> data;
        data = read_text_columns(filename);
        if (data.size() != 5 || data[0].empty())
            {std::cerr << "Brak danych lub zła liczba kolumn: " << filename << "\n"; return;}

        const size_t n_scales = 30;
        std::vector<double> epsilons = math_utils::linspace(std::log(0.1), std::log(0.001), n_scales);
        for (double& e : epsilons)
            e = std::exp(e);

        std::vector<size_t> counts = box_counting::count_boxes(data, epsilons);

        auto f = prepare_data_file("box_counting_verification/series5d_box_counting_" + param + ".dat");
        f << "# eps N\n";
        for (size_t i = 0; i < n_scales; ++i)
            f << epsilons[i] << " " << counts[i] << "\n";
    }

}





