
#include "market/YieldCurve.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <utility>

namespace fi {

YieldCurve::YieldCurve(
    const Date& referenceDate,
    std::vector<double> maturities,
    std::vector<double> zeroRates,
    DayCountConvention dayCount
)
    : referenceDate_(referenceDate),
      maturities_(std::move(maturities)),
      zeroRates_(std::move(zeroRates)),
      dayCount_(dayCount)
{
    // Validate curve dimensions
    if (maturities_.empty() ||
        maturities_.size() != zeroRates_.size()) {
        throw std::invalid_argument(
            "Invalid curve dimensions"
        );
    }

    // Validate curve nodes
    for (std::size_t i = 0;
         i < maturities_.size(); ++i) {

        if (!std::isfinite(maturities_[i]) ||
            maturities_[i] <= 0.0 ||
            !std::isfinite(zeroRates_[i])) {
            throw std::invalid_argument(
                "Invalid curve node"
            );
        }

        // Maturities must be strictly increasing
        if (i > 0 &&
            maturities_[i] <= maturities_[i - 1]) {
            throw std::invalid_argument(
                "Maturities must be strictly increasing"
            );
        }
    }
}

const Date& YieldCurve::referenceDate() const {
    return referenceDate_;
}

double YieldCurve::timeFromReference(
    const Date& date
) const {
    return yearFraction(
        referenceDate_,
        date,
        dayCount_
    );
}

double YieldCurve::zeroRate(
    double maturity
) const {
    // Validate requested maturity
    if (!std::isfinite(maturity) ||
        maturity < 0.0) {
        throw std::invalid_argument(
            "Invalid maturity"
        );
    }

    // Flat extrapolation on the left
    if (maturity <= maturities_.front()) {
        return zeroRates_.front();
    }

    // Flat extrapolation on the right
    if (maturity >= maturities_.back()) {
        return zeroRates_.back();
    }

    // Find the first node >= maturity
    const auto it = std::lower_bound(
        maturities_.begin(),
        maturities_.end(),
        maturity
    );

    // Get the right and left node indices
    const std::size_t right =
        static_cast<std::size_t>(
            it - maturities_.begin()
        );

    const std::size_t left = right - 1;

    const double t1 = maturities_[left];
    const double t2 = maturities_[right];

    const double r1 = zeroRates_[left];
    const double r2 = zeroRates_[right];

    // Linear interpolation
    const double weight =
        (maturity - t1) / (t2 - t1);

    return r1 + weight * (r2 - r1);
}

double YieldCurve::discountFactor(
    double maturity
) const {
    const double rate = zeroRate(maturity);

    return std::exp(-rate * maturity);
}

double YieldCurve::discountFactor(
    const Date& date
) const {
    const double maturity =
        timeFromReference(date);

    return discountFactor(maturity);
}

double YieldCurve::forwardRate(
    double t1,
    double t2
) const {
    if (!std::isfinite(t1) ||
        !std::isfinite(t2) ||
        t1 < 0.0 || t2 <= t1) {
        throw std::invalid_argument(
            "Invalid forward rate period"
        );
    }

    const double df1 = discountFactor(t1);
    const double df2 = discountFactor(t2);

    return (df1 / df2 - 1.0) / (t2 - t1);
}

double YieldCurve::presentValue(
    const CashFlow& cashFlow
) const {
    return cashFlow.amount() *
        discountFactor(cashFlow.paymentDate());
}

const std::vector<double>&
YieldCurve::maturities() const {
    return maturities_;
}

const std::vector<double>&
YieldCurve::zeroRates() const {
    return zeroRates_;
}

} // namespace fi
