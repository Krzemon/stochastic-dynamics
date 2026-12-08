#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>

#include "config.hpp"
#include "math_utils.hpp"
#include "chaos/box_counting.hpp"
#include "systems.hpp"

namespace test_shapes_modes
{
    void test_shapes(size_t dimension)
    {
        const size_t n_scales = 30;
        std::vector<double> epsilons = math_utils::linspace(std::log(0.5), std::log(0.001), n_scales);
        for (double& e : epsilons) 
            e = std::exp(e);

        if (dimension == 1)
        {
            // ===== 1D: Punkt =====
            {
                std::vector<std::vector<double>> point = {{0.5}};
                std::vector<size_t> counts = box_counting::count_boxes(point, epsilons);
                auto f = prepare_data_file("box_counting_verification/1d_point.dat");
                f << "# 1D: Punkt | D_theoretical = 0.0\n# eps N\n";
                for (size_t i = 0; i < n_scales; ++i)
                    f << epsilons[i] << " " << counts[i] << "\n";
                std::cout << "Zapisano: 1d_point.dat | D_theoretical = 0.0\n";
            }

            // ===== 1D: Odcinek =====
            {
                std::vector<double> x;
                for (size_t i = 0; i < 1000; ++i)
                    x.push_back(static_cast<double>(i) / 1000.0);
                std::vector<std::vector<double>> segment = {x};
                std::vector<size_t> counts = box_counting::count_boxes(segment, epsilons);
                auto f = prepare_data_file("box_counting_verification/1d_segment.dat");
                f << "# 1D: Odcinek [0, 1] | D_theoretical = 1.0\n# eps N\n";
                for (size_t i = 0; i < n_scales; ++i)
                    f << epsilons[i] << " " << counts[i] << "\n";
                std::cout << "Zapisano: 1d_segment.dat | D_theoretical = 1.0\n";
            }

            // ===== 1D: Krzywa periodyczna (sinus) =====
            {
                std::vector<double> x;
                for (size_t i = 0; i < 2000; ++i) {
                    double t = 2.0 * M_PI * i / 2000.0;
                    x.push_back(0.5 + 0.3 * std::sin(t));
                }
                std::vector<std::vector<double>> sine = {x};
                std::vector<size_t> counts = box_counting::count_boxes(sine, epsilons);
                auto f = prepare_data_file("box_counting_verification/1d_sine.dat");
                f << "# 1D: Krzywa periodyczna (sinus) | D_theoretical = 1.0\n# eps N\n";
                for (size_t i = 0; i < n_scales; ++i)
                    f << epsilons[i] << " " << counts[i] << "\n";
                std::cout << "Zapisano: 1d_sine.dat | D_theoretical = 1.0\n";
            }
        }
        else if (dimension == 2)
        {
            // ===== 2D: Punkt =====
            {
                std::vector<std::vector<double>> point = {{0.5}, {0.5}};
                std::vector<size_t> counts = box_counting::count_boxes(point, epsilons);
                auto f = prepare_data_file("box_counting_verification/2d_point.dat");
                f << "# 2D: Punkt | D_theoretical = 0.0\n# eps N\n";
                for (size_t i = 0; i < n_scales; ++i)
                    f << epsilons[i] << " " << counts[i] << "\n";
                std::cout << "Zapisano: 2d_point.dat | D_theoretical = 0.0\n";
            }

            // ===== 2D: Odcinek =====
            {
                std::vector<double> x, y;
                for (size_t i = 0; i < 1000; ++i) {
                    x.push_back(static_cast<double>(i) / 1000.0);
                    y.push_back(0.5);
                }
                std::vector<std::vector<double>> segment = {x, y};
                std::vector<size_t> counts = box_counting::count_boxes(segment, epsilons);
                auto f = prepare_data_file("box_counting_verification/2d_segment.dat");
                f << "# 2D: Odcinek poziomy | D_theoretical = 1.0\n# eps N\n";
                for (size_t i = 0; i < n_scales; ++i)
                    f << epsilons[i] << " " << counts[i] << "\n";
                std::cout << "Zapisano: 2d_segment.dat | D_theoretical = 1.0\n";
            }

            // ===== 2D: Koło =====
            {
                std::vector<double> x, y;
                for (size_t i = 0; i < 2000; ++i) {
                    double theta = 2.0 * M_PI * i / 2000.0;
                    x.push_back(0.5 + 0.3 * std::cos(theta));
                    y.push_back(0.5 + 0.3 * std::sin(theta));
                }
                std::vector<std::vector<double>> circle = {x, y};
                std::vector<size_t> counts = box_counting::count_boxes(circle, epsilons);
                auto f = prepare_data_file("box_counting_verification/2d_circle.dat");
                f << "# 2D: Koło (promień 0.3) | D_theoretical = 1.0\n# eps N\n";
                for (size_t i = 0; i < n_scales; ++i)
                    f << epsilons[i] << " " << counts[i] << "\n";
                std::cout << "Zapisano: 2d_circle.dat | D_theoretical = 1.0\n";
            }

            // ===== 2D: Krzywa periodyczna (spirala) =====
            {
                std::vector<double> x, y;
                for (size_t i = 0; i < 3000; ++i) {
                    double t = 4.0 * M_PI * i / 3000.0;
                    double r = 0.1 + 0.2 * (i / 3000.0);
                    x.push_back(0.5 + r * std::cos(t));
                    y.push_back(0.5 + r * std::sin(t));
                }
                std::vector<std::vector<double>> spiral = {x, y};
                std::vector<size_t> counts = box_counting::count_boxes(spiral, epsilons);
                auto f = prepare_data_file("box_counting_verification/2d_spiral.dat");
                f << "# 2D: Spirala | D_theoretical = 1.0\n# eps N\n";
                for (size_t i = 0; i < n_scales; ++i)
                    f << epsilons[i] << " " << counts[i] << "\n";
                std::cout << "Zapisano: 2d_spiral.dat | D_theoretical = 1.0\n";
            }
        }
        else if (dimension == 3)
        {
            // ===== 3D: Punkt =====
            {
                std::vector<std::vector<double>> point = {{0.5}, {0.5}, {0.5}};
                std::vector<size_t> counts = box_counting::count_boxes(point, epsilons);
                auto f = prepare_data_file("box_counting_verification/3d_point.dat");
                f << "# 3D: Punkt | D_theoretical = 0.0\n# eps N\n";
                for (size_t i = 0; i < n_scales; ++i)
                    f << epsilons[i] << " " << counts[i] << "\n";
                std::cout << "Zapisano: 3d_point.dat | D_theoretical = 0.0\n";
            }

            // ===== 3D: Odcinek =====
            {
                std::vector<double> x, y, z;
                for (size_t i = 0; i < 1000; ++i) {
                    x.push_back(static_cast<double>(i) / 1000.0);
                    y.push_back(0.5);
                    z.push_back(0.5);
                }
                std::vector<std::vector<double>> segment = {x, y, z};
                std::vector<size_t> counts = box_counting::count_boxes(segment, epsilons);
                auto f = prepare_data_file("box_counting_verification/3d_segment.dat");
                f << "# 3D: Odcinek | D_theoretical = 1.0\n# eps N\n";
                for (size_t i = 0; i < n_scales; ++i)
                    f << epsilons[i] << " " << counts[i] << "\n";
                std::cout << "Zapisano: 3d_segment.dat | D_theoretical = 1.0\n";
            }

            // ===== 3D: Krzywa periodyczna (helisa) =====
            {
                std::vector<double> x, y, z;
                for (size_t i = 0; i < 3000; ++i) {
                    double t = 4.0 * M_PI * i / 3000.0;
                    x.push_back(0.5 + 0.3 * std::cos(t));
                    y.push_back(0.5 + 0.3 * std::sin(t));
                    z.push_back(static_cast<double>(i) / 3000.0);
                }
                std::vector<std::vector<double>> helix = {x, y, z};
                std::vector<size_t> counts = box_counting::count_boxes(helix, epsilons);
                auto f = prepare_data_file("box_counting_verification/3d_helix.dat");
                f << "# 3D: Helisa | D_theoretical = 1.0\n# eps N\n";
                for (size_t i = 0; i < n_scales; ++i)
                    f << epsilons[i] << " " << counts[i] << "\n";
                std::cout << "Zapisano: 3d_helix.dat | D_theoretical = 1.0\n";
            }
        }
        else
        {
            throw std::invalid_argument("Wymiar musi być 1, 2 lub 3");
        }
    }

    void test_lorenz()
    {
        const size_t n_scales = 30;
        std::vector<double> epsilons = math_utils::linspace(std::log(0.5), std::log(0.001), n_scales);
        for (double& e : epsilons) 
            e = std::exp(e);

        std::vector<double> x, y, z;
        systems::lorenz(50000, 0.01, 5000, 10.0, 28.0, 8.0/3.0, x, y, z);
        std::vector<std::vector<double>> lorenz = {x, y, z};
        std::vector<size_t> counts = box_counting::count_boxes(lorenz, epsilons);
        auto f = prepare_data_file("box_counting_verification/3d_lorenz.dat");
        f << "# 3D: Atraktor Lorentza | D_theoretical ≈ 2.05 (Grassberger-Procaccia)\n# eps N\n";
        for (size_t i = 0; i < n_scales; ++i)
            f << epsilons[i] << " " << counts[i] << "\n";
        std::cout << "Zapisano: 3d_lorenz.dat | D_theoretical ≈ 2.05\n";
        std::cout << "Źródło: Grassberger P., Procaccia I. (1983) Characterization of strange attractors. PRL 50(5)\n";
    }
}
