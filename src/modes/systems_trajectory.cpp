#include <iostream>
#include <fstream>
#include <iomanip>
#include <functional>
#include <string>
#include <vector>
#include <array>
#include <cmath>
#include <stdexcept>

#include "config.hpp"
#include "systems.hpp"
#include "math_utils.hpp"
#include "chaos/box_counting.hpp"
#include "chaos/correlation_dimension.hpp"
#include "chaos/lyapunov.hpp"

namespace systems_modes
{
    struct Mode
    {
        std::string system;
        std::string method;
        std::function<void()> run;
    };

    // ---------------- LORENZ ----------------

    void lorenz_box_counting()
    {
        const std::vector<systems::LorenzCase> cases = {
            {"klasyczny", 10.0, 28.0, 8.0 / 3.0},
            {"rho60", 10.0, 60.0, 8.0 / 3.0},
            {"sigma16", 16.0, 45.92, 4.0}
        };
        const size_t n = 200000;
        const double dt = 0.01;
        const size_t skip = 2000;
        const size_t n_scales = 25;
        const size_t i0 = 4, i1 = 20;

        std::vector<double> epsilons = math_utils::linspace(std::log(0.5), std::log(0.002), n_scales);
        for (double& epsilon : epsilons)
            epsilon = std::exp(epsilon);

        for (const systems::LorenzCase& c : cases)
        {
            std::vector<double> x, y, z;
            systems::lorenz(n, dt, skip, c.sigma, c.rho, c.beta, x, y, z);

            std::vector<size_t> counts = box_counting::count_boxes({x, y, z}, epsilons);
            std::ofstream file = prepare_data_file("box_counting/lorenz_" + c.name + ".out");
            file << std::setprecision(10);
            file << "# sigma=" << c.sigma << " rho=" << c.rho << " beta=" << c.beta << " n=" << n << "\n";
            file << "# eps N\n";
            for (size_t i = 0; i < n_scales; ++i)
                file << epsilons[i] << " " << counts[i] << "\n";

            std::vector<double> log_eps, log_n;
            for (size_t i = i0; i < i1; ++i)
            {
                log_eps.push_back(std::log(epsilons[i]));
                log_n.push_back(std::log(static_cast<double>(counts[i])));
            }
            std::cout << "lorenz " << c.name << ": D_box = " << -math_utils::regression(log_eps, log_n) << "\n";
        }
    }

    void lorenz_correlation()
    {
        const std::vector<systems::LorenzCase> cases = {
            {"klasyczny", 10.0, 28.0, 8.0 / 3.0},
            {"rho60", 10.0, 60.0, 8.0 / 3.0},
            {"sigma16", 16.0, 45.92, 4.0}
        };
        const size_t n = 200000;
        const double dt = 0.01;
        const size_t skip = 2000;
        const size_t n_scales = 25;
        const size_t i0 = 4, i1 = 20;
        const size_t corr_points = 10000;
        const size_t stride = 20;

        std::vector<double> epsilons = math_utils::linspace(std::log(0.5), std::log(0.002), n_scales);
        for (double& epsilon : epsilons)
            epsilon = std::exp(epsilon);

        for (const systems::LorenzCase& c : cases)
        {
            std::vector<double> x, y, z;
            systems::lorenz(n, dt, skip, c.sigma, c.rho, c.beta, x, y, z);

            std::vector<double> xs, ys, zs;
            for (size_t i : math_utils::arange<size_t>(0, corr_points * stride, stride))
            {
                xs.push_back(x[i]);
                ys.push_back(y[i]);
                zs.push_back(z[i]);
            }
            std::vector<double> corr = correlation_dimension::correlation_integral({xs, ys, zs}, epsilons);

            std::ofstream file = prepare_data_file("correlation/lorenz_" + c.name + ".out");
            file << std::setprecision(10);
            file << "# sigma=" << c.sigma << " rho=" << c.rho << " beta=" << c.beta << " n=" << xs.size() << "\n";
            file << "# eps C\n";
            for (size_t i = 0; i < n_scales; ++i)
                file << epsilons[i] << " " << corr[i] << "\n";

            std::vector<double> log_eps, log_c;
            for (size_t i = i0; i < i1; ++i)
            {
                log_eps.push_back(std::log(epsilons[i]));
                log_c.push_back(std::log(corr[i]));
            }
            std::cout << "lorenz " << c.name << ": nu = " << math_utils::regression(log_eps, log_c) << "\n";
        }
    }

    void lorenz_trajectory()
    {
        const std::vector<systems::LorenzCase> cases = {
            {"klasyczny", 10.0, 28.0, 8.0 / 3.0},
            {"rho60", 10.0, 60.0, 8.0 / 3.0},
            {"sigma16", 16.0, 45.92, 4.0}
        };
        const size_t n = 200000;
        const double dt = 0.01;
        const size_t skip = 2000;

        for (const systems::LorenzCase& c : cases)
        {
            std::vector<double> x, y, z;
            systems::lorenz(n, dt, skip, c.sigma, c.rho, c.beta, x, y, z);

            std::ofstream file = prepare_data_file("systems/lorenz_" + c.name + "_traj.csv");
            file << std::setprecision(10);
            file << "x,y,z\n";
            for (size_t i = n - 20000; i < n; i += 2)
                file << x[i] << "," << y[i] << "," << z[i] << "\n";
            std::cout << "lorenz " << c.name << ": zapisano trajektorię\n";
        }
    }

    // ---------------- LOGISTIC ----------------

    void logistic_box_counting()
    {
        const std::vector<systems::LogisticCase> cases = {
            {"r32", 3.2, 0.5},
            {"r35", 3.5, 0.5},
            {"r39", 3.9, 0.5}
        };
        const size_t n = 200000;
        const size_t skip = 2000;
        const size_t n_scales = 25;
        const size_t i0 = 4, i1 = 20;

        std::vector<double> epsilons = math_utils::linspace(std::log(0.5), std::log(0.002), n_scales);
        for (double& epsilon : epsilons)
            epsilon = std::exp(epsilon);

        for (const systems::LogisticCase& c : cases)
        {
            std::vector<double> x;
            systems::logistic(n, skip, c.r, c.x0, x);

            std::vector<size_t> counts = box_counting::count_boxes({x}, epsilons);
            std::ofstream file = prepare_data_file("box_counting/logistic_" + c.name + ".out");
            file << std::setprecision(10);
            file << "# r=" << c.r << " x0=" << c.x0 << " n=" << n << "\n";
            file << "# eps N\n";
            for (size_t i = 0; i < n_scales; ++i)
                file << epsilons[i] << " " << counts[i] << "\n";

            std::vector<double> log_eps, log_n;
            for (size_t i = i0; i < i1; ++i)
            {
                log_eps.push_back(std::log(epsilons[i]));
                log_n.push_back(std::log(static_cast<double>(counts[i])));
            }
            std::cout << "logistic " << c.name << ": D_box = " << -math_utils::regression(log_eps, log_n) << "\n";
        }
    }

    void logistic_correlation()
    {
        const std::vector<systems::LogisticCase> cases = {
            {"r32", 3.2, 0.5},
            {"r35", 3.5, 0.5},
            {"r39", 3.9, 0.5}
        };
        const size_t n = 200000;
        const size_t skip = 2000;
        const size_t n_scales = 25;
        const size_t i0 = 4, i1 = 20;
        const size_t corr_points = 10000;

        std::vector<double> epsilons = math_utils::linspace(std::log(0.5), std::log(0.002), n_scales);
        for (double& epsilon : epsilons)
            epsilon = std::exp(epsilon);

        for (const systems::LogisticCase& c : cases)
        {
            std::vector<double> x;
            systems::logistic(n, skip, c.r, c.x0, x);

            std::vector<double> xs(x.begin(), x.begin() + corr_points);
            std::vector<double> corr = correlation_dimension::correlation_integral({xs}, epsilons);

            std::ofstream file = prepare_data_file("correlation/logistic_" + c.name + ".out");
            file << std::setprecision(10);
            file << "# r=" << c.r << " x0=" << c.x0 << " n=" << xs.size() << "\n";
            file << "# eps C\n";
            for (size_t i = 0; i < n_scales; ++i)
                file << epsilons[i] << " " << corr[i] << "\n";

            std::vector<double> log_eps, log_c;
            for (size_t i = i0; i < i1; ++i)
            {
                log_eps.push_back(std::log(epsilons[i]));
                log_c.push_back(std::log(corr[i]));
            }
            std::cout << "logistic " << c.name << ": nu = " << math_utils::regression(log_eps, log_c) << "\n";
        }
    }

    void logistic_trajectory()
    {
        const std::vector<systems::LogisticCase> cases = {
            {"r32", 3.2, 0.5},
            {"r35", 3.5, 0.5},
            {"r39", 3.9, 0.5}
        };
        const size_t n = 200000;
        const size_t skip = 2000;

        for (const systems::LogisticCase& c : cases)
        {
            std::vector<double> x;
            systems::logistic(n, skip, c.r, c.x0, x);

            std::ofstream file = prepare_data_file("systems/logistic_" + c.name + "_traj.out");
            file << std::setprecision(10);
            for (size_t i = n - 10000; i < n; ++i)
                file << x[i] << "\n";
            std::cout << "logistic " << c.name << ": zapisano trajektorię\n";
        }
    }

    const std::vector<Mode>& modes_table()
    {
        static const std::vector<Mode> table = {
            {"lorenz",   "box_counting", lorenz_box_counting},
            {"lorenz",   "correlation",  lorenz_correlation},
            {"lorenz",   "trajectory",   lorenz_trajectory},

            {"logistic", "box_counting", logistic_box_counting},
            {"logistic", "correlation",  logistic_correlation},
            {"logistic", "trajectory",   logistic_trajectory}
        };
        return table;
    }

    void run(const std::string& system, const std::string& method)
    {
        for (const Mode& m : modes_table())
            if (m.system == system && m.method == method)
            {
                m.run();
                return;
            }

        std::string available;
        for (const Mode& m : modes_table())
            available += "\n  " + m.system + " " + m.method;
        throw std::invalid_argument("Nieznany tryb: " + system + " " + method + "\nDostępne:" + available);
    }
}
