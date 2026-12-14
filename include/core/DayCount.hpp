
#pragma once

#include "core/Date.hpp"

namespace fi {

// Supported day count conventions
enum class DayCountConvention {
    ACT_360,
    ACT_365F,
    THIRTY_E_360
};

// Calculate the year fraction between two dates
double yearFraction(
    const Date& start,
    const Date& end,
    DayCountConvention convention
);

} // namespace fi
