
#include "core/Date.hpp"

#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace fi {

Date::Date(int year, unsigned month, unsigned day) {
    // Construct a calendar date
    const std::chrono::year_month_day ymd{
        std::chrono::year{year},
        std::chrono::month{month},
        std::chrono::day{day}
    };

    // Validate the date
    if (year < 1 || year > 9999 ||
        month < 1 || month > 12 ||
        day < 1 || day > 31 ||
        !ymd.ok()) {
        throw std::invalid_argument("Invalid date");
    }

    // Convert the calendar date to a day-based time point
    date_ = std::chrono::sys_days{ymd};
}

int Date::year() const {
    const std::chrono::year_month_day ymd{date_};

    return static_cast<int>(ymd.year());
}

unsigned Date::month() const {
    const std::chrono::year_month_day ymd{date_};

    return static_cast<unsigned>(ymd.month());
}

unsigned Date::day() const {
    const std::chrono::year_month_day ymd{date_};

    return static_cast<unsigned>(ymd.day());
}

long Date::daysUntil(const Date& other) const {
    return (other.date_ - date_).count();
}

std::string Date::toString() const {
    std::ostringstream oss;

    oss << std::setfill('0')
        << std::setw(4) << year() << '-'
        << std::setw(2) << month() << '-'
        << std::setw(2) << day();

    return oss.str();
}

bool Date::operator==(const Date& other) const {
    return date_ == other.date_;
}

bool Date::operator<(const Date& other) const {
    return date_ < other.date_;
}

} // namespace fi
