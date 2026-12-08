// #include "config.hpp"
// #include "math_utils.hpp"
// #include "phase_space.hpp"
// #include "box_counting.hpp"
// #include "systems.hpp"

// #include <algorithm>
// #include <fstream>
// #include <iostream>
// #include <string>
// #include <stdexcept>

#include <iostream>
#include <fstream>
#include <string>

#include "modes/systems_modes.cpp"
#include "modes/pq_modes.cpp"
#include "modes/test_shapes_modes.cpp"


// POLECONE
const std::vector<std::string> files = {
    "4750/y_266_11_od_0_4.75000.out", // punkt staly
    "6000/y_266_11_od_0_6.00000.out", // quasiperiodyczne
    "7500/y_266_11_od_0_7.50000.out", // periodyczne
    "8390/y_266_11_od_0_8.39000.out", // chaos
};

int main(int argc, char* argv[]) {
    #ifdef _OPENMP
        std::cout << "[INFO] OpenMP: ON\n";
    #else
        std::cout << "[INFO] OpenMP: OFF\n";
    #endif
    prepare_directories(false,false);

    try {
        // ===== WERYFIKACJA BOX COUNTING =====
        test_shapes_modes::test_shapes(1);
        test_shapes_modes::test_shapes(2);
        test_shapes_modes::test_shapes(3);
        test_shapes_modes::test_lorenz();
    }
    catch (const std::exception& e) {
        std::cerr << "Błąd: " << e.what() << "\n";
        return 1;
    }

    // ===== PRZYKŁAD UŻYCIA INNYCH TRYBÓW =====
    // Aby uruchomić analizę PQ, odkomentuj poniżej:
    // try {
    //     pq_modes::run("pq_dtheta");
    // }
    // catch (const std::exception& e) {
    //     std::cerr << "Błąd: " << e.what() << "\n";
    //     return 1;
    // }

    return 0;
}
