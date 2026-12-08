#include "chaos/box_counting.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

namespace box_counting
{
    std::vector<std::vector<double>> normalize(const std::vector<std::vector<double>>& columns)
    {
        // Wspólny zakres dla wszystkich kolumn — zachowuje proporcje geometryczne.
        // Normalizacja per-kolumna rozciągałaby skupione kolumny (np. punkt stały)
        // do [0,1], fałszując wymiar fraktalny.
        double global_range = 0.0;
        for (const auto& column : columns)
        {
            double lo = *std::min_element(column.begin(), column.end());
            double hi = *std::max_element(column.begin(), column.end());
            global_range = std::max(global_range, hi - lo);
        }
        if (global_range < 1e-12)
            global_range = 1.0;   // zbiór jednopunktowy: tylko przesunięcie, bez skalowania

        std::vector<std::vector<double>> result = columns;
        for (auto& column : result)
        {
            double lo = *std::min_element(column.begin(), column.end());
            for (double& value : column)
                value = (value - lo) / global_range;
        }
        return result;
    }

    std::vector<size_t> count_boxes(const std::vector<std::vector<double>>& columns, const std::vector<double>& epsilons)
    {
        if (columns.empty() || columns[0].empty())
            throw std::invalid_argument("Brak danych.");

        size_t d = columns.size();
        size_t n = columns[0].size();
        for (const auto& column : columns)
            if (column.size() != n)
                throw std::invalid_argument("Kolumny muszą mieć tę samą długość.");

        std::vector<std::vector<double>> data = normalize(columns);

        std::vector<size_t> counts;
        for (double epsilon : epsilons)
        {
            if (epsilon <= .0)
                throw std::invalid_argument("epsilon musi być dodatnie.");

            // indeks pudełka każdego punktu
            std::vector<std::vector<long long>> boxes(n, std::vector<long long>(d));
            for (size_t i=0; i<n; ++i)
                for (size_t j=0; j<d; ++j)
                    boxes[i][j] = static_cast<long long>(std::floor(data[j][i] / epsilon));

            // liczba różnych pudełek
            std::sort(boxes.begin(), boxes.end());
            counts.push_back(std::unique(boxes.begin(), boxes.end()) - boxes.begin());
        }
        return counts;
    }

    std::vector<std::vector<long long>> occupied_boxes(const std::vector<std::vector<double>>& columns, double epsilon)
    {
        if (columns.empty() || columns[0].empty())
            throw std::invalid_argument("Brak danych.");
        if (epsilon <= .0)
            throw std::invalid_argument("epsilon musi być dodatnie.");

        size_t d = columns.size();
        size_t n = columns[0].size();
        for (const auto& column : columns)
            if (column.size() != n)
                throw std::invalid_argument("Kolumny muszą mieć tę samą długość.");

        std::vector<std::vector<double>> data = normalize(columns);

        std::vector<std::vector<long long>> boxes(n, std::vector<long long>(d));
        for (size_t i=0; i<n; ++i)
            for (size_t j=0; j<d; ++j)
                boxes[i][j] = static_cast<long long>(std::floor(data[j][i] / epsilon));

        std::sort(boxes.begin(), boxes.end());
        boxes.erase(std::unique(boxes.begin(), boxes.end()), boxes.end());
        return boxes;
    }
}