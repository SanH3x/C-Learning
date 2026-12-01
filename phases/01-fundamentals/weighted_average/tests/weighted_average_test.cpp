#include "weighted_average/weighted_average.hpp"

#include <gtest/gtest.h>

using fundamentals::Assessment;
using fundamentals::weighted_average;

TEST(WeightedAverage, ComputesWeightedMean) {
    const std::vector<Assessment> items = {{"P1", 8.0, 2.0}, {"P2", 6.0, 3.0}};
    const auto result = weighted_average(items);
    ASSERT_TRUE(result.has_value());
    EXPECT_NEAR(*result, 6.8, 1e-9);  // (8*2 + 6*3) / 5
}

TEST(WeightedAverage, EqualWeightsMatchArithmeticMean) {
    const std::vector<Assessment> items = {{"A", 4.0, 1.0}, {"B", 6.0, 1.0}, {"C", 8.0, 1.0}};
    EXPECT_NEAR(*weighted_average(items), 6.0, 1e-9);
}

TEST(WeightedAverage, EmptyListHasNoAverage) { EXPECT_FALSE(weighted_average({}).has_value()); }

TEST(WeightedAverage, ZeroTotalWeightHasNoAverage) {
    const std::vector<Assessment> items = {{"A", 10.0, 0.0}, {"B", 5.0, 0.0}};
    EXPECT_FALSE(weighted_average(items).has_value());
}

TEST(WeightedAverage, NegativeWeightIsRejected) {
    const std::vector<Assessment> items = {{"A", 10.0, 3.0}, {"B", 5.0, -1.0}};
    EXPECT_FALSE(weighted_average(items).has_value());
}

TEST(WeightedAverage, TotalWeightSumsAllWeights) {
    const std::vector<Assessment> items = {{"A", 1.0, 1.5}, {"B", 1.0, 2.5}};
    EXPECT_DOUBLE_EQ(fundamentals::total_weight(items), 4.0);
}
