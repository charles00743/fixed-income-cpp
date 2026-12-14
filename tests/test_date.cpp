
#include <gtest/gtest.h>

#include "core/Date.hpp"

#include <stdexcept>

TEST(DateTest, ConstructorAndGetters) {
    const fi::Date date(2026, 12, 14);

    EXPECT_EQ(date.year(), 2026);
    EXPECT_EQ(date.month(), 12u);
    EXPECT_EQ(date.day(), 14u);
}

TEST(DateTest, StringConversion) {
    const fi::Date date(2026, 2, 5);

    EXPECT_EQ(date.toString(), "2026-02-05");
}

TEST(DateTest, DaysBetweenDates) {
    const fi::Date start(2026, 12, 14);
    const fi::Date end(2027, 6, 14);

    EXPECT_EQ(start.daysUntil(end), 182);
}

TEST(DateTest, LeapYear) {
    const fi::Date start(2024, 2, 28);
    const fi::Date end(2024, 3, 1);

    EXPECT_EQ(start.daysUntil(end), 2);
}

TEST(DateTest, ComparisonOperators) {
    const fi::Date d1(2026, 12, 14);
    const fi::Date d2(2027, 12, 14);
    const fi::Date d3(2026, 12, 14);

    EXPECT_TRUE(d1 < d2);
    EXPECT_TRUE(d1 == d3);
}

TEST(DateTest, InvalidDate) {
    EXPECT_THROW(
        fi::Date(2026, 2, 30),
        std::invalid_argument
    );
}
