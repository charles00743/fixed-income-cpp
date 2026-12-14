
#include <gtest/gtest.h>

#include "core/Date.hpp"
#include "core/DayCount.hpp"

#include <stdexcept>

TEST(DayCountTest, ACT360) {
    const fi::Date start(2026, 12, 14);
    const fi::Date end(2027, 6, 14);

    const double result = fi::yearFraction(
        start,
        end,
        fi::DayCountConvention::ACT_360
    );

    EXPECT_NEAR(result, 182.0 / 360.0, 1e-12);
}

TEST(DayCountTest, ACT365F) {
    const fi::Date start(2026, 12, 14);
    const fi::Date end(2027, 6, 14);

    const double result = fi::yearFraction(
        start,
        end,
        fi::DayCountConvention::ACT_365F
    );

    EXPECT_NEAR(result, 182.0 / 365.0, 1e-12);
}

TEST(DayCountTest, ThirtyE360) {
    const fi::Date start(2026, 12, 14);
    const fi::Date end(2027, 6, 14);

    const double result = fi::yearFraction(
        start,
        end,
        fi::DayCountConvention::THIRTY_E_360
    );

    EXPECT_NEAR(result, 0.5, 1e-12);
}

TEST(DayCountTest, SameDate) {
    const fi::Date date(2026, 12, 14);

    EXPECT_DOUBLE_EQ(
        fi::yearFraction(
            date,
            date,
            fi::DayCountConvention::ACT_365F
        ),
        0.0
    );
}

TEST(DayCountTest, InvalidDateOrder) {
    const fi::Date start(2027, 12, 14);
    const fi::Date end(2026, 12, 14);

    EXPECT_THROW(
        fi::yearFraction(
            start,
            end,
            fi::DayCountConvention::ACT_365F
        ),
        std::invalid_argument
    );
}

TEST(DayCountTest, ThirtyE360MonthEnd) {
    const fi::Date start(2027, 1, 31);
    const fi::Date end(2027, 3, 31);

    EXPECT_NEAR(
        fi::yearFraction(
            start,
            end,
            fi::DayCountConvention::THIRTY_E_360
        ),
        60.0 / 360.0,
        1e-12
    );
}
