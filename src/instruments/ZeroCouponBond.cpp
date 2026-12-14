
#include "instruments/ZeroCouponBond.hpp"

#include <cmath>
#include <stdexcept>

namespace fi {

ZeroCouponBond::ZeroCouponBond(
    double notional,
    const Date& maturityDate
)
    : notional_(notional),
      maturityDate_(maturityDate)
{
    // Validate the bond notional
    if (!std::isfinite(notional) ||
        notional <= 0.0) {
        throw std::invalid_argument(
            "Bond notional must be positive and finite"
        );
    }
}

double ZeroCouponBond::npv(
    const YieldCurve& curve
) const {
    // A matured bond has no remaining cash flow
    if (maturityDate_ < curve.referenceDate()) {
        return 0.0;
    }

    // Discount the redemption cash flow
    return curve.presentValue(cashFlow());
}

std::string ZeroCouponBond::name() const {
    return "Zero Coupon Bond";
}

const Date& ZeroCouponBond::maturityDate() const {
    return maturityDate_;
}

double ZeroCouponBond::notional() const {
    return notional_;
}

CashFlow ZeroCouponBond::cashFlow() const {
    return CashFlow(
        maturityDate_,
        notional_
    );
}

} // namespace fi
