#pragma once

#include <vector>
#include <array>
#include <string>

namespace systems
{
    struct LorenzCase
    {
        std::string name;
        double sigma, rho, beta;
    };
    /**
     * @brief Atraktor Lorentza
     */
    void lorenz(size_t n, double dt, size_t skip, double sigma, double rho, double beta,
                std::vector<double>& x, std::vector<double>& y, std::vector<double>& z);


    struct LogisticCase
    {
        std::string name;
        double r, x0;
    };
    /**
     * @brief Równanie logistyczne
     */
    void logistic(size_t n, size_t skip, double r, double x0,
                    std::vector<double>& x);
}
