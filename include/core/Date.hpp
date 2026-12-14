
#pragma once

#include <chrono>
#include <string>

namespace fi {

class Date {
public:
    // Constructor
    Date(int year, unsigned month, unsigned day);

    // Date components
    int year() const;
    unsigned month() const;
    unsigned day() const;

    // Calculate the number of days until another date
    long daysUntil(const Date& other) const;

    // Convert the date to a string
    std::string toString() const;

    // Comparison operators
    bool operator==(const Date& other) const;
    bool operator<(const Date& other) const;

private:
    std::chrono::sys_days date_;
};

} // namespace fi
