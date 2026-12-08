#include <iostream>
#include <fstream>
#include <string>

#include "modes/systems_trajectory.cpp"
#include "modes/pq_modes.cpp"
#include "modes/systems_box_counting.cpp"
#include "modes/series5d_box_counting.cpp"

// 4750 - punt stały, 
// 6000 - quasiperiodyczne i 
// 7500 - periodyczne.
// 8390 - chaos


const std::vector<std::string> files = {
    "4750/y_266_11_od_0_4.75000.out",
    "6000/y_266_11_od_0_6.00000.out",
    "7500/y_266_11_od_0_7.50000.out",
    "8390/y_266_11_od_0_8.39000.out",
};

int main(int argc, char* argv[]) {
    #ifdef _OPENMP
        std::cout << "[INFO] OpenMP: ON\n";
    #else
        std::cout << "[INFO] OpenMP: OFF\n";
    #endif
    prepare_directories(false,false);

    try {
        systems_box_counting::test_shapes(1);
        systems_box_counting::test_shapes(2);
        systems_box_counting::test_lorenz_cases();
        systems_box_counting::test_logistic_cases();
        // series5d_box_counting::test_series_5d();
    }
    catch (const std::exception& e) {
        std::cerr << "Błąd: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
