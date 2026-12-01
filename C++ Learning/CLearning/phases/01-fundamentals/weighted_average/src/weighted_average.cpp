#include "weighted_average/weighted_average.hpp"

namespace fundamentals {

double total_weight(const std::vector<Assessment>& assessments) {
    double total = 0.0;
    for (const auto& a : assessments) {
        total += a.weight;
    }
    return total;
}

std::optional<double> weighted_average(const std::vector<Assessment>& assessments) {
    double weighted_sum = 0.0;
    double weights = 0.0;

    for (const auto& a : assessments) {
        if (a.weight < 0.0) {
            return std::nullopt;
        }
        weighted_sum += a.grade * a.weight;
        weights += a.weight;
    }

    if (weights <= 0.0) {
        return std::nullopt;
    }
    return weighted_sum / weights;
}

}  // namespace fundamentals
