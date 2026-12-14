#include "chaos/box_counting.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

namespace box_counting
{
    namespace
    {
        using Boxes = std::vector<std::vector<long long>>;

        void validate(const std::vector<std::vector<double>>& data)
        {
            if (data.empty() || data[0].empty())
                throw std::invalid_argument("Brak danych.");

            for (const auto& col : data)
                if (col.size() != data[0].size())
                    throw std::invalid_argument("Nierówne długości kolumn.");
        }

        Boxes box_indices(const std::vector<std::vector<double>>& data,
                          double epsilon)
        {
            if (epsilon <= 0.0)
                throw std::invalid_argument("Epsilon musi być dodatnie.");

            const size_t d = data.size();
            const size_t n = data[0].size();

            Boxes boxes(n, std::vector<long long>(d));

            for (size_t i = 0; i < n; ++i)
                for (size_t j = 0; j < d; ++j)
                    boxes[i][j] = static_cast<long long>(
                        std::floor(data[j][i] / epsilon));

            return boxes;
        }

        void keep_unique(Boxes& boxes)
        {
            std::sort(boxes.begin(), boxes.end());
            boxes.erase(std::unique(boxes.begin(), boxes.end()), boxes.end());
        }
    }

    std::vector<size_t> count_boxes(
        const std::vector<std::vector<double>>& data,
        const std::vector<double>& epsilons)
    {
        validate(data);

        std::vector<size_t> counts;
        counts.reserve(epsilons.size());

        for (double epsilon : epsilons)
        {
            Boxes boxes = box_indices(data, epsilon);
            keep_unique(boxes);
            counts.push_back(boxes.size());
        }

        return counts;
    }
}