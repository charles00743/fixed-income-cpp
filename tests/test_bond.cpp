
#include <gtest/gtest.h>

#include "instruments/ZeroCouponBond.hpp"
#include "instruments/Instrument.hpp"
#include "market/YieldCurve.hpp"

#include <cmath>
#include <memory>
#include <stdexcept>

TEST(BondTest, ZeroCouponBondPricing) {
    const fi::Date today(2026, 12, 14);

    const fi::YieldCurve curve(
        today,
        {1.0, 5.0, 10.0},
        {0.03, 0.03, 0.03}
    );

    const fi::ZeroCouponBond bond(
        1'000'000.0,
        fi::Date(2031, 12, 14)
    );

    const double t = 1826.0 / 365.0;

    const double expected =
        1'000'000.0 * std::exp(-0.03 * t);

    EXPECT_NEAR(bond.npv(curve), expected, 1e-8);
}

TEST(BondTest, MaturedBond) {
    const fi::YieldCurve curve(
        fi::Date(2026, 12, 14),
        {1.0, 5.0},
        {0.02, 0.03}
    );

    const fi::ZeroCouponBond bond(
        1'000'000.0,
        fi::Date(2025, 12, 14)
    );

    EXPECT_DOUBLE_EQ(bond.npv(curve), 0.0);
}

TEST(BondTest, MaturityOnValuationDate) {
    const fi::Date today(2026, 12, 14);

    const fi::YieldCurve curve(
        today,
        {1.0, 5.0},
        {0.02, 0.03}
    );

    const fi::ZeroCouponBond bond(
        1'000'000.0,
        today
    );

    EXPECT_DOUBLE_EQ(
        bond.npv(curve),
        1'000'000.0
    );
}

TEST(BondTest, InvalidNotional) {
    EXPECT_THROW(
        fi::ZeroCouponBond(
            -1000.0,
            fi::Date(2031, 12, 14)
        ),
        std::invalid_argument
    );
}

TEST(BondTest, InterestRateSensitivity) {
    const fi::Date today(2026, 12, 14);

    const fi::YieldCurve lowRateCurve(
        today,
        {1.0, 5.0, 10.0},
        {0.02, 0.02, 0.02}
    );

    const fi::YieldCurve highRateCurve(
        today,
        {1.0, 5.0, 10.0},
        {0.03, 0.03, 0.03}
    );

    const fi::ZeroCouponBond bond(
        1'000'000.0,
        fi::Date(2031, 12, 14)
    );

    EXPECT_GT(
        bond.npv(lowRateCurve),
        bond.npv(highRateCurve)
    );
}

TEST(BondTest, PolymorphicPricing) {
    const fi::Date today(2026, 12, 14);

    const fi::YieldCurve curve(
        today,
        {1.0, 5.0},
        {0.03, 0.03}
    );

    const std::unique_ptr<fi::Instrument> bond =
        std::make_unique<fi::ZeroCouponBond>(
            1'000'000.0,
            fi::Date(2027, 12, 14)
        );

    EXPECT_EQ(
        bond->name(),
        "Zero Coupon Bond"
    );

    EXPECT_NEAR(
        bond->npv(curve),
        1'000'000.0 * std::exp(-0.03),
        1e-8
    );
}
