
#include <gtest/gtest.h>

#include "core/CashFlow.hpp"

#include <limits>
#include <stdexcept>

TEST(CashFlowTest, ConstructorAndGetters) {
    const fi::Date date(2027, 12, 14);
    const fi::CashFlow cf(date, 30'000.0);

    EXPECT_TRUE(cf.paymentDate() == date);
    EXPECT_DOUBLE_EQ(cf.amount(), 30'000.0);
}

TEST(CashFlowTest, NegativeCashFlow) {
    const fi::CashFlow cf(
        fi::Date(2027, 12, 14),
        -30'000.0
    );

    EXPECT_DOUBLE_EQ(cf.amount(), -30'000.0);
}

TEST(CashFlowTest, InvalidAmount) {
    EXPECT_THROW(
        fi::CashFlow(
            fi::Date(2027, 12, 14),
            std::numeric_limits<double>::infinity()
        ),
        std::invalid_argument
    );
}
