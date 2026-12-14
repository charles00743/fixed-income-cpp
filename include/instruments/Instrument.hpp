
#pragma once

#include "core/Date.hpp"
#include "market/YieldCurve.hpp"

#include <string>

namespace fi {

class Instrument {
public:
    // Virtual destructor
    virtual ~Instrument() = default;

    // Calculate the net present value
    virtual double npv(
        const YieldCurve& curve
    ) const = 0;

    // Return the instrument name
    virtual std::string name() const = 0;

    // Return the maturity date
    virtual const Date& maturityDate() const = 0;
};

} // namespace fi
