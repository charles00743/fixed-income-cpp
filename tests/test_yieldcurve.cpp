
#include <gtest/gtest.h>

#include "market/YieldCurve.hpp"
#include "core/CashFlow.hpp"

#include <cmath>
#include <stdexcept>

namespace {

// Create a synthetic yield curve
fi::YieldCurve makeTestCurve() {
    return fi::YieldCurve(
        fi::Date(2026, 12, 14),
        {1.0, 2.0, 3.0, 5.0, 10.0},
        {0.021, 0.023, 0.025, 0.028, 0.030}
    );
}

} // namespace

TEST(YieldCurveTest, ExactCurveNode) {
    const auto curve = makeTestCurve();

    EXPECT_NEAR(curve.zeroRate(3.0), 0.025, 1e-12);
    EXPECT_NEAR(curve.zeroRate(5.0), 0.028, 1e-12);
}

TEST(YieldCurveTest, LinearInterpolation) {
    const auto curve = makeTestCurve();

    EXPECT_NEAR(
        curve.zeroRate(4.0),
        0.0265,
        1e-12
    );
}

TEST(YieldCurveTest, DiscountFactor) {
    const auto curve = makeTestCurve();

    EXPECT_NEAR(
        curve.discountFactor(5.0),
        std::exp(-0.028 * 5.0),
        1e-12
    );
}

TEST(YieldCurveTest, DiscountFactorAtZero) {
    const auto curve = makeTestCurve();

    EXPECT_DOUBLE_EQ(
        curve.discountFactor(0.0),
        1.0
    );
}

TEST(YieldCurveTest, ForwardRate) {
    const auto curve = makeTestCurve();

    const double expected =
        std::exp(0.029) - 1.0;

    EXPECT_NEAR(
        curve.forwardRate(2.0, 3.0),
        expected,
        1e-12
    );
}

TEST(YieldCurveTest, FlatExtrapolation) {
    const auto curve = makeTestCurve();

    EXPECT_NEAR(
        curve.zeroRate(0.5),
        0.021,
        1e-12
    );

    EXPECT_NEAR(
        curve.zeroRate(40.0),
        0.030,
        1e-12
    );
}

TEST(YieldCurveTest, CashFlowPresentValue) {
    const auto curve = makeTestCurve();

    const fi::CashFlow cf(
        fi::Date(2027, 12, 14),
        1'000'000.0
    );

    EXPECT_NEAR(
        curve.presentValue(cf),
        1'000'000.0 * std::exp(-0.021),
        1e-8
    );
}

TEST(YieldCurveTest, InvalidMaturity) {
    const auto curve = makeTestCurve();

    EXPECT_THROW(
        curve.discountFactor(-1.0),
        std::invalid_argument
    );
}

TEST(YieldCurveTest, InvalidCurveDimensions) {
    EXPECT_THROW(
        fi::YieldCurve(
            fi::Date(2026, 12, 14),
            {1.0, 2.0},
            {0.02}
        ),
        std::invalid_argument
    );
}

TEST(YieldCurveTest, UnsortedMaturities) {
    EXPECT_THROW(
        fi::YieldCurve(
            fi::Date(2026, 12, 14),
            {5.0, 2.0},
            {0.02, 0.03}
        ),
        std::invalid_argument
    );
}

TEST(YieldCurveTest, NegativeInterestRate) {
    const fi::YieldCurve curve(
        fi::Date(2026, 12, 14),
        {1.0, 5.0},
        {-0.005, -0.005}
    );

    EXPECT_GT(curve.discountFactor(5.0), 1.0);
}
