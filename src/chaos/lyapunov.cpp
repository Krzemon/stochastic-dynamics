// #include "chaos/lyapunov.hpp"

// #include <cmath>
// #include <stdexcept>

// namespace lyapunov
// {
//     double calc_lapunow(const Map& f, const Map& f_prim, double x0, double mu, size_t n_trans, size_t n_iter)
//     {
//         if (n_iter == 0)
//             throw std::invalid_argument("n_iter musi być dodatnie.");

//         double x = x0;
//         for (size_t i = 0; i < n_trans; ++i)
//             x = f(x, mu);

//         double s = 0.0;
//         for (size_t i = 0; i < n_iter; ++i)
//         {
//             s += std::log(std::abs(f_prim(x, mu)) + 1e-14);
//             x = f(x, mu);
//         }
//         return s / n_iter;
//     }

//     std::vector<double> scan_lapunow(const Map& f, const Map& f_prim, double x0, const std::vector<double>& mus, size_t n_trans, size_t n_iter)
//     {
//         std::vector<double> result;
//         for (double mu : mus)
//             result.push_back(calc_lapunow(f, f_prim, x0, mu, n_trans, n_iter));
//         return result;
//     }

//     double calc_lapunow_flow(const Flow& f, const Jacobian& jac, std::array<double, 3> s0, double dt, size_t n_trans, size_t n_iter)
//     {
//         if (n_iter == 0 || dt <= .0)
//             throw std::invalid_argument("n_iter i dt muszą być dodatnie.");

//         using State = std::array<double, 6>;   // (s_0, s_1, s_2, v_0, v_1, v_2)

//         auto deriv = [&](const State& u)
//         {
//             std::array<double, 3> s = {u[0], u[1], u[2]};
//             std::array<double, 3> F = f(s);
//             std::array<std::array<double, 3>, 3> J = jac(s);
//             State d;
//             for (size_t i=0; i<3; ++i)
//             {
//                 d[i] = F[i];
//                 d[3 + i] = J[i][0] * u[3] + J[i][1] * u[4] + J[i][2] * u[5];
//             }
//             return d;
//         };

//         const double v0 = 1.0 / std::sqrt(3.0);
//         State u = {s0[0], s0[1], s0[2], v0, v0, v0};

//         double sum = 0.0;
//         for (size_t i=0; i<n_trans+n_iter; ++i)
//         {
//             State t;
//             State k1 = deriv(u);
//             for (size_t j=0; j<6; ++j) t[j] = u[j] + 0.5*dt*k1[j];
//             State k2 = deriv(t);
//             for (size_t j=0; j<6; ++j) t[j] = u[j] + 0.5*dt*k2[j];
//             State k3 = deriv(t);
//             for (size_t j=0; j<6; ++j) t[j] = u[j] + dt*k3[j];
//             State k4 = deriv(t);
//             for (size_t j=0; j<6; ++j)
//                 u[j] += dt / 6.0 * (k1[j] + 2.0*k2[j] + 2.0*k3[j] + k4[j]);

//             double norm = std::sqrt(u[3]*u[3] + u[4]*u[4] + u[5]*u[5]);
//             for (size_t j=3; j<6; ++j)
//                 u[j] /= norm;
//             if (i >= n_trans)
//                 sum += std::log(norm);
//         }
//         return sum / (n_iter * dt);
//     }
// }
