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
    // void calc_box_counting(const std::string& filename)
    void calc_box_counting(const std::string& filename, double eps_min = 0.0001, double eps_max = 0.5, size_t n_scales = 30)
    {
        const std::string param = extract_param(filename);
        if (param.empty()) 
            {std::cerr << "Nieoczekiwany format nazwy pliku: " << filename << "\n"; return;}
        // else
           // std::cout << "Dla: " << filename << " : (param: " << param << ")\n";


        std::vector<std::vector<double>> data;
        data = read_text_columns((data_in_dir / filename).string());
        if (data.size() != 5 || data[0].empty())
            {std::cerr << "Brak danych lub zła liczba kolumn: " << filename << "\n"; return;}

        // std::vector<double> epsilons = box_counting::make_epsilons(data);
        // if (epsilons.empty()) 
        //     {std::cerr << "Nie można dobrać zakresu eps dla: " << filename << "\n";return;}

        std::vector<double> epsilons = math_utils::linspace(std::log(eps_max), std::log(eps_min), n_scales);
        for (double& e : epsilons)
            e = std::exp(e);

        // std::vector<size_t> counts = box_counting::count_boxes(data, epsilons);
        // auto f = prepare_data_file("box_counting/series5d_" + param + ".dat");
        // f << "# eps N\n";
        // for (size_t i = 0; i < epsilons.size(); ++i)
        //     f << epsilons[i] << " " << counts[i] << "\n";



        const auto normalized = math_utils::normalize_common_range(data);
        // const std::vector<size_t> lengths = {150000, 50000, 10000, 1000, 100};
        const std::vector<size_t> lengths = {100};

        for (size_t n : lengths)
        {
            if (n == 0 || n > normalized[0].size())
                continue;

            // Pobranie ostatnich n punktów
            std::vector<std::vector<double>> subset;
            for (const auto& col : normalized)
                subset.emplace_back(col.end() - n, col.end());

            const auto counts = box_counting::count_boxes(subset, epsilons);

            auto f = prepare_data_file("box_counting/series5d_" + param + "_" + std::to_string(n) + ".dat");
            f << "# eps N\n";
            for (size_t i = 0; i < epsilons.size(); ++i)
                f << epsilons[i] << " " << counts[i] << "\n";
        }



// DOPASOWANIE

        // std::vector<double> x, y;
        // const size_t n = data[0].size();

        // for (size_t i = 0; i < epsilons.size(); ++i)
        // {
        //     if (counts[i] > 1 && counts[i] < 0.1 * n)
        //     {
        //         x.push_back(std::log(1.0 / epsilons[i]));
        //         y.push_back(std::log(counts[i]));
        //     }
        // }

        // if (*std::max_element(counts.begin(), counts.end()) == 1)
        // {
        //     std::cout << "Param: " << param << " D = 0\n";
        // }
        // else if (x.size() >= 5)
        // {
        //     const double D = math_utils::regression(x, y);
        //     std::cout << "Param: " << param << " D = " << D << "\n";
        // }
        // else
        // {
        //     std::cerr << "Za mało punktów do regresji: " << param << "\n";
        // }





// BOX COUNTING BEZ NORMALIZACJI

        // std::vector<size_t> counts_raw =
        //     box_counting::count_boxes_raw(data, epsilons);

        // auto f_raw = prepare_data_file(
        //     "box_counting/series5d_raw_" + param + ".dat");

        // f_raw << "# eps N\n";

        // for (size_t i = 0; i < epsilons.size(); ++i)
        //     f_raw << epsilons[i] << " " << counts_raw[i] << "\n";

        // std::vector<double> x_raw, y_raw;

        // for (size_t i = 0; i < epsilons.size(); ++i)
        // {
        //     if (counts_raw[i] > 1 && counts_raw[i] < 0.1 * n)
        //     {
        //         x_raw.push_back(std::log(1.0 / epsilons[i]));
        //         y_raw.push_back(std::log(counts_raw[i]));
        //     }
        // }

        // if (*std::max_element(counts_raw.begin(), counts_raw.end()) == 1)
        // {
        //     std::cout << "Param: " << param << " D_raw = 0\n";
        // }
        // else if (x_raw.size() >= 5)
        // {
        //     const double D_raw = math_utils::regression(x_raw, y_raw);
        //     std::cout << "Param: " << param << " D_raw = " << D_raw << "\n";
        // }
        // else
        // {
        //     std::cerr << "Za mało punktów do regresji RAW: " << param << "\n";
        // }


    }

}





