
#include "core/DayCount.hpp"

#include <algorithm>
#include <stdexcept>

namespace fi {

double yearFraction(
    const Date& start,
    const Date& end,
    DayCountConvention convention
) {
    // Validate the date order
    if (end < start) {
        throw std::invalid_argument(
            "End date must not be earlier than start date"
        );
    }

    switch (convention) {

        case DayCountConvention::ACT_360:
            return start.daysUntil(end) / 360.0;

        case DayCountConvention::ACT_365F:
            return start.daysUntil(end) / 365.0;

        case DayCountConvention::THIRTY_E_360: {
            const int y1 = start.year();
            const int y2 = end.year();

            const int m1 =
                static_cast<int>(start.month());

            const int m2 =
                static_cast<int>(end.month());

            const int d1 = std::min(
                static_cast<int>(start.day()), 30
            );

            const int d2 = std::min(
                static_cast<int>(end.day()), 30
            );

            const int days =
                360 * (y2 - y1)
                + 30 * (m2 - m1)
                + (d2 - d1);

            return days / 360.0;
        }

        default:
            throw std::invalid_argument(
                "Unsupported day count convention"
            );
    }
}

} // namespace fi
