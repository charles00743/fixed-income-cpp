
#pragma once

#include "instruments/Instrument.hpp"
#include "core/CashFlow.hpp"

namespace fi {

class ZeroCouponBond : public Instrument {
public:
    // Constructor
    ZeroCouponBond(
        double notional,
        const Date& maturityDate
    );

    // Instrument interface
    double npv(
        const YieldCurve& curve
    ) const override;

    std::string name() const override;

    const Date& maturityDate() const override;

    // Bond-specific methods
    double notional() const;

    CashFlow cashFlow() const;

private:
    double notional_;
    Date maturityDate_;
};

} // namespace fi
