#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>

#include "config.hpp"
#include "math_utils.hpp"
#include "chaos/box_counting.hpp"
#include "systems.hpp"

namespace systems_box_counting
{
    void test_shapes(size_t dimension)
    {
        const size_t n_scales = 30;
        std::vector<double> epsilons = math_utils::linspace(std::log(0.5), std::log(0.001), n_scales);
        for (double& e : epsilons) 
            e = std::exp(e);

        if (dimension == 1)
        {
            std::vector<double> point_x;
            for (size_t i = 0; i < 100; ++i)
                point_x.push_back(0.5);
            std::vector<std::vector<double>> point = {point_x};
            std::vector<size_t> counts = box_counting::count_boxes(point, epsilons);
            auto f = prepare_data_file("box_counting_verification/1d_punkt.dat");
            f << "# eps N\n";
            for (size_t i = 0; i < n_scales; ++i)
                f << epsilons[i] << " " << counts[i] << "\n";

            std::vector<double> x;
            for (size_t i = 0; i < 1000; ++i)
                x.push_back(static_cast<double>(i) / 1000.0);
            std::vector<std::vector<double>> segment = {x};
            counts = box_counting::count_boxes(segment, epsilons);
            f = prepare_data_file("box_counting_verification/1d_odcinek.dat");
            f << "# eps N\n";
            for (size_t i = 0; i < n_scales; ++i)
                f << epsilons[i] << " " << counts[i] << "\n";

            std::vector<double> sine_x;
            for (size_t i = 0; i < 2000; ++i) {
                double t = 2.0 * M_PI * i / 2000.0;
                sine_x.push_back(0.5 + 0.3 * std::sin(t));
            }
            std::vector<std::vector<double>> sine = {sine_x};
            counts = box_counting::count_boxes(sine, epsilons);
            f = prepare_data_file("box_counting_verification/1d_sinus.dat");
            f << "# eps N\n";
            for (size_t i = 0; i < n_scales; ++i)
                f << epsilons[i] << " " << counts[i] << "\n";
        }
        else if (dimension == 2)
        {
            std::vector<double> point_x, point_y;
            for (size_t i = 0; i < 100; ++i) {
                point_x.push_back(0.5);
                point_y.push_back(0.5);
            }
            std::vector<std::vector<double>> point = {point_x, point_y};
            std::vector<size_t> counts = box_counting::count_boxes(point, epsilons);
            auto f = prepare_data_file("box_counting_verification/2d_punkt.dat");
            f << "# eps N\n";
            for (size_t i = 0; i < n_scales; ++i)
                f << epsilons[i] << " " << counts[i] << "\n";

            std::vector<double> x, y;
            for (size_t i = 0; i < 1000; ++i) {
                x.push_back(static_cast<double>(i) / 1000.0);
                y.push_back(0.5);
            }
            std::vector<std::vector<double>> segment = {x, y};
            counts = box_counting::count_boxes(segment, epsilons);
            f = prepare_data_file("box_counting_verification/2d_odcinek.dat");
            f << "# eps N\n";
            for (size_t i = 0; i < n_scales; ++i)
                f << epsilons[i] << " " << counts[i] << "\n";

            std::vector<double> cx, cy;
            for (size_t i = 0; i < 2000; ++i) {
                double theta = 2.0 * M_PI * i / 2000.0;
                cx.push_back(0.5 + 0.3 * std::cos(theta));
                cy.push_back(0.5 + 0.3 * std::sin(theta));
            }
            std::vector<std::vector<double>> circle = {cx, cy};
            counts = box_counting::count_boxes(circle, epsilons);
            f = prepare_data_file("box_counting_verification/2d_kolo.dat");
            f << "# eps N\n";
            for (size_t i = 0; i < n_scales; ++i)
                f << epsilons[i] << " " << counts[i] << "\n";

            std::vector<double> sx, sy;
            for (size_t i = 0; i < 3000; ++i) {
                double t = 4.0 * M_PI * i / 3000.0;
                double r = 0.1 + 0.2 * (i / 3000.0);
                sx.push_back(0.5 + r * std::cos(t));
                sy.push_back(0.5 + r * std::sin(t));
            }
            std::vector<std::vector<double>> spiral = {sx, sy};
            counts = box_counting::count_boxes(spiral, epsilons);
            f = prepare_data_file("box_counting_verification/2d_spirala.dat");
            f << "# eps N\n";
            for (size_t i = 0; i < n_scales; ++i)
                f << epsilons[i] << " " << counts[i] << "\n";
        }
    }

    void test_lorenz_cases()
    {
        const size_t n_scales = 30;
        std::vector<double> epsilons = math_utils::linspace(std::log(0.5), std::log(0.001), n_scales);
        for (double& e : epsilons) 
            e = std::exp(e);

        std::vector<systems::LorenzCase> cases = {
            {"lorenz_rho28", 10.0, 28.0, 8.0/3.0},
            {"lorenz_rho40", 10.0, 40.0, 8.0/3.0},
            {"lorenz_rho50", 10.0, 50.0, 8.0/3.0},
        };

        for (const auto& case_params : cases) {
            std::vector<double> x, y, z;
            systems::lorenz(50000, 0.01, 5000, case_params.sigma, case_params.rho, case_params.beta, x, y, z);
            std::vector<std::vector<double>> lorenz = {x, y, z};
            std::vector<size_t> counts = box_counting::count_boxes(lorenz, epsilons);
            auto f = prepare_data_file("box_counting_verification/" + case_params.name + ".dat");
            f << "# eps N\n";
            for (size_t i = 0; i < n_scales; ++i)
                f << epsilons[i] << " " << counts[i] << "\n";
        }
    }

    void test_logistic_cases()
    {
        const size_t n_scales = 30;
        std::vector<double> epsilons = math_utils::linspace(std::log(0.5), std::log(0.001), n_scales);
        for (double& e : epsilons) 
            e = std::exp(e);

        std::vector<systems::LogisticCase> cases = {
            {"logistic_r35", 3.5, 0.1},
            {"logistic_r39", 3.9, 0.1},
            {"logistic_r40", 4.0, 0.1},
        };

        for (const auto& case_params : cases) {
            std::vector<double> x;
            systems::logistic(10000, 1000, case_params.r, case_params.x0, x);
            std::vector<std::vector<double>> logistic = {x};
            std::vector<size_t> counts = box_counting::count_boxes(logistic, epsilons);
            auto f = prepare_data_file("box_counting_verification/" + case_params.name + ".dat");
            f << "# eps N\n";
            for (size_t i = 0; i < n_scales; ++i)
                f << epsilons[i] << " " << counts[i] << "\n";
        }
    }
}
