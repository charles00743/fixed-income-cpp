
#pragma once

#include "core/Date.hpp"
#include "core/DayCount.hpp"
#include "core/CashFlow.hpp"

#include <vector>

namespace fi {

class YieldCurve {
public:
    // Constructor
    YieldCurve(
        const Date& referenceDate,
        std::vector<double> maturities,
        std::vector<double> zeroRates,
        DayCountConvention dayCount =
            DayCountConvention::ACT_365F
    );

    // Reference date
    const Date& referenceDate() const;

    // Convert a date into a year fraction
    double timeFromReference(const Date& date) const;

    // Interpolated zero rate
    double zeroRate(double maturity) const;

    // Discount factors
    double discountFactor(double maturity) const;

    double discountFactor(const Date& date) const;

    // Simple forward rate
    double forwardRate(double t1, double t2) const;

    // Present value of a cash flow
    double presentValue(const CashFlow& cashFlow) const;

    // Curve nodes
    const std::vector<double>& maturities() const;

    const std::vector<double>& zeroRates() const;

private:
    Date referenceDate_;

    std::vector<double> maturities_;
    std::vector<double> zeroRates_;

    DayCountConvention dayCount_;
};

} // namespace fi
