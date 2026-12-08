#include "systems.hpp"

#include <array>
#include <cmath>
#include <vector>

namespace systems{

    // Atraktor Lorentza
    void lorenz(size_t n, double dt, size_t skip, double sigma, double rho, double beta,
                std::vector<double>& x, std::vector<double>& y, std::vector<double>& z)
    {
        auto f = [&](const std::array<double, 3>& s)
        {
            return std::array<double, 3>{sigma * (s[1] - s[0]),
                                        s[0] * (rho - s[2]) - s[1],
                                        s[0] * s[1] - beta * s[2]};
        };

        x.clear(); y.clear(); z.clear();
        x.reserve(n); y.reserve(n); z.reserve(n);

        std::array<double, 3> s = {1.0, 1.0, 1.0};
        for (size_t i=0; i<n+skip; ++i)
        {
            std::array<double, 3> t;
            std::array<double, 3> k1 = f(s);
            for (size_t j=0; j<3; ++j) t[j] = s[j] + 0.5*dt*k1[j];
            std::array<double, 3> k2 = f(t);
            for (size_t j=0; j<3; ++j) t[j] = s[j] + 0.5*dt*k2[j];
            std::array<double, 3> k3 = f(t);
            for (size_t j=0; j<3; ++j) t[j] = s[j] + dt*k3[j];
            std::array<double, 3> k4 = f(t);
            for (size_t j=0; j<3; ++j)
                s[j] += dt / 6.0 * (k1[j] + 2.0*k2[j] + 2.0*k3[j] + k4[j]);

            if (i >= skip)
            {
                x.push_back(s[0]);
                y.push_back(s[1]);
                z.push_back(s[2]);
            }
        }
    }



    void logistic(size_t n, size_t skip, double r,double x0,
                    std::vector<double>& x)
    {
        x.clear();
        x.reserve(n);
        double value = x0;

        for (size_t i = 0; i < n + skip; ++i)
        {
            value = r * value * (1.0 - value);
            if (i >= skip)
                x.push_back(value);
        }
    }

} // namespace systems
