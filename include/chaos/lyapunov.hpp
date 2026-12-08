#pragma once

// #include <vector>
// #include <array>
// #include <functional>
// #include <cstddef>

// namespace lyapunov
// {
//     using Map = std::function<double(double, double)>;   // f(x, mu)

//     using Flow = std::function<std::array<double, 3>(const std::array<double, 3>&)>;
//     using Jacobian = std::function<std::array<std::array<double, 3>, 3>(const std::array<double, 3>&)>;

//     /**
//      * @brief Wykładnik Lapunowa mapy 1D:
//      * @param f       mapa x_{n+1} = f(x, mu)
//      * @param f_prim  pochodna df/dx (x, mu)
//      * @param n_trans liczba iteracji odrzuconych (relaksacja do atraktora)
//      * @param n_iter  liczba iteracji uśredniania
//      */
//     double calc_lapunow(const Map& f, const Map& f_prim, double x0, double mu, size_t n_trans, size_t n_iter);

//     /**
//      * @brief Wykładnik Lapunowa dla każdego mu z listy
//      */
//     std::vector<double> scan_lapunow(const Map& f, const Map& f_prim, double x0, const std::vector<double>& mus, size_t n_trans, size_t n_iter);

//     /**
//      * @brief Największy wykładnik Lapunowa przepływu 3D (metoda Benettina z równaniem wariacyjnym)
//      * @note  Całkowany RK4 układ (s, v): ds/dt = f(s), dv/dt = J(s) v, z renormalizacją v w każdym kroku.
//      */
//     double calc_lapunow_flow(const Flow& f, const Jacobian& jac, std::array<double, 3> s0, double dt, size_t n_trans, size_t n_iter);
// }
