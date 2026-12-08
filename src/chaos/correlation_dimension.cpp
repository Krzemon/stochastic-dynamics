#include "chaos/correlation_dimension.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

namespace correlation_dimension
{
    std::vector<std::vector<double>> normalize(const std::vector<std::vector<double>>& columns)
    {
        // Wspólny zakres — zachowuje proporcje geometryczne (jak w box_counting).
        double global_range = 0.0;
        for (const auto& column : columns)
        {
            double lo = *std::min_element(column.begin(), column.end());
            double hi = *std::max_element(column.begin(), column.end());
            global_range = std::max(global_range, hi - lo);
        }
        if (global_range < 1e-12)
            global_range = 1.0;

        std::vector<std::vector<double>> result = columns;
        for (auto& column : result)
        {
            double lo = *std::min_element(column.begin(), column.end());
            for (double& value : column)
                value = (value - lo) / global_range;
        }
        return result;
    }

    double squared_distance(const std::vector<std::vector<double>>& columns, size_t i, size_t j)
    {
        double sum = 0.0;
        for (const auto& column : columns)
        {
            double diff = column[i] - column[j];
            sum += diff * diff;
        }
        return sum;
    }

    std::vector<double> correlation_integral(const std::vector<std::vector<double>>& columns,
                                             const std::vector<double>& epsilons,
                                             size_t theiler_window)
    {
        if (columns.empty() || columns[0].empty())
            throw std::invalid_argument("Brak danych.");

        size_t n = columns[0].size();
        for (const auto& column : columns)
            if (column.size() != n)
                throw std::invalid_argument("Kolumny muszą mieć tę samą długość.");
        for (double epsilon : epsilons)
            if (epsilon <= .0)
                throw std::invalid_argument("epsilon musi być dodatnie.");

        std::vector<std::vector<double>> data = normalize(columns);

        std::vector<double> eps2(epsilons.size());
        for (size_t k=0; k<epsilons.size(); ++k)
            eps2[k] = epsilons[k] * epsilons[k];

        // jedno przejście po parach: dla każdej pary zliczamy do wszystkich epsilon
        std::vector<size_t> counts(epsilons.size(), 0);
        size_t pairs = 0;
        for (size_t i=0; i<n; ++i)
            for (size_t j=i+1+theiler_window; j<n; ++j)
            {
                double r2 = squared_distance(data, i, j);
                for (size_t k=0; k<epsilons.size(); ++k)
                    if (r2 < eps2[k])
                        ++counts[k];
                ++pairs;
            }
        if (pairs == 0)
            throw std::invalid_argument("Za mało punktów względem okna Theilera.");

        std::vector<double> result;
        for (size_t count : counts)
            result.push_back(static_cast<double>(count) / pairs);
        return result;
    }

    double estimate_exponent(const std::vector<double>& epsilons, const std::vector<double>& values)
    {
        if (epsilons.size() != values.size())
            throw std::invalid_argument("epsilons i values muszą mieć ten sam rozmiar.");

        // regresja liniowa y = a x + b, x = log eps, y = log value
        double sx = 0.0, sy = 0.0, sxx = 0.0, sxy = 0.0;
        size_t m = 0;
        for (size_t i=0; i<epsilons.size(); ++i)
        {
            if (values[i] <= .0)
                continue;
            double x = std::log(epsilons[i]);
            double y = std::log(values[i]);
            sx += x;
            sy += y;
            sxx += x * x;
            sxy += x * y;
            ++m;
        }
        if (m < 2)
            throw std::runtime_error("Za mało punktów do regresji.");

        return (m * sxy - sx * sy) / (m * sxx - sx * sx);
    }

    std::vector<std::vector<double>> delay_embedding(const std::vector<double>& series, size_t dimension, size_t tau)
    {
        if (dimension == 0 || tau == 0)
            throw std::invalid_argument("dimension i tau muszą być dodatnie.");
        size_t shift = (dimension - 1) * tau;
        if (series.size() <= shift)
            throw std::invalid_argument("Szereg za krótki dla zadanego d i tau.");

        size_t n = series.size() - shift;
        std::vector<std::vector<double>> result(dimension, std::vector<double>(n));
        for (size_t k=0; k<dimension; ++k)
            for (size_t i=0; i<n; ++i)
                result[k][i] = series[i + k * tau];
        return result;
    }
}