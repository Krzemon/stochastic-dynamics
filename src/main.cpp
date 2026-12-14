#include <iostream>
#include <fstream>
#include <string>
#include <map>

// #include "modes/systems_trajectory.cpp"
// #include "modes/pq_modes.cpp"
// #include "modes/systems_box_counting.cpp"
#include "modes/series_5d.cpp"

extern const std::map<int, std::string> trunced_series;
// extern const std::vector<std::string> full_series;

int main(int argc, char* argv[]) {
    #ifdef _OPENMP
        std::cout << "[INFO] OpenMP: ON\n";
    #else
        std::cout << "[INFO] OpenMP: OFF\n";
    #endif
    prepare_directories();

    try {
/// @brief SKIPPING
        // for(auto file : full_series) skip_rows_to_file(file, 100151);
        
/// @brief PQ

        // for (const auto& [id, filename] : trunced_series)
        // {
        //     func(filename);
        // }


/// @brief BOX COUNTING 
        // systems_box_counting::test_shapes(1);
        // systems_box_counting::test_lorenz_cases();
        // systems_box_counting::test_logistic_cases();


        series_5d::calc_box_counting(trunced_series.at(4750), 0.001, 0.5, 30);
        series_5d::calc_box_counting(trunced_series.at(6000), 0.001, 0.5, 30);
        series_5d::calc_box_counting(trunced_series.at(7500), 0.001, 0.5, 30);
        series_5d::calc_box_counting(trunced_series.at(8390), 0.001, 0.5, 30);
    

    }
    catch (const std::exception& e) {
        std::cerr << "Błąd: " << e.what() << "\n";
        return 1;
    }

    return 0;
}

const std::map<int, std::string> trunced_series = {
    {4750, "y_266_11_od_0_4.75000_skip100151.dat"},
    {6000, "y_266_11_od_0_6.00000_skip100151.dat"},
    {7500, "y_266_11_od_0_7.50000_skip100151.dat"},
    {8390, "y_266_11_od_0_8.39000_skip100151.dat"},
};

// const std::vector<std::string> full_series = {
//     "y_266_11_od_0_4.75000.out",
//     "y_266_11_od_0_6.00000.out",
//     "y_266_11_od_0_7.50000.out",
//     "y_266_11_od_0_8.39000.out",
// };