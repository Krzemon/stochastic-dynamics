#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>

#include "config.hpp"
#include "math_utils.hpp"
#include "chaos/box_counting.hpp"

namespace series5d_box_counting
{
    void compute_5d_box_counting(const std::string& filename, const std::string& name)
    {
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Nie można otworzyć: " << filename << "\n";
            return;
        }

        std::vector<double> x1, x2, x3, x4, x5;
        std::string line;
        size_t row = 0;
        size_t skip_rows = 230151;
        size_t take_rows = 50000;

        while (std::getline(file, line)) {
            if (row < skip_rows) {
                row++;
                continue;
            }
            if (row >= skip_rows + take_rows) break;

            double v1, v2, v3, v4, v5;
            if (std::sscanf(line.c_str(), "%lf %lf %lf %lf %lf", &v1, &v2, &v3, &v4, &v5) == 5) {
                x1.push_back(v1);
                x2.push_back(v2);
                x3.push_back(v3);
                x4.push_back(v4);
                x5.push_back(v5);
            }
            row++;
        }
        file.close();

        if (x1.empty()) {
            std::cerr << "Brak danych: " << filename << "\n";
            return;
        }

        const size_t n_scales = 30;
        std::vector<double> epsilons = math_utils::linspace(std::log(0.5), std::log(0.001), n_scales);
        for (double& e : epsilons) 
            e = std::exp(e);

        std::vector<std::vector<double>> data = {x1, x2, x3, x4, x5};
        std::vector<size_t> counts = box_counting::count_boxes(data, epsilons);

        auto f = prepare_data_file("box_counting_verification/" + name + ".dat");
        f << "# eps N\n";
        for (size_t i = 0; i < n_scales; ++i)
            f << epsilons[i] << " " << counts[i] << "\n";
    }

    void test_series_5d()
    {
        std::vector<std::pair<std::string, std::string>> cases = {
            {"0=local/data_in/4750/y_266_11_od_0_4.75000.out", "series5d_4750"},
            {"0=local/data_in/6000/y_266_11_od_0_6.00000.out", "series5d_6000"},
            {"0=local/data_in/7500/y_266_11_od_0_7.50000.out", "series5d_7500"},
            {"0=local/data_in/8390/y_266_11_od_0_8.39000.out", "series5d_8390"},
        };

        for (const auto& [filepath, name] : cases) {
            compute_5d_box_counting(filepath, name);
        }
    }
}
