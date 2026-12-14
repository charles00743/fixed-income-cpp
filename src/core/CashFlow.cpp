
#include "core/CashFlow.hpp"

#include <cmath>
#include <stdexcept>

namespace fi {

CashFlow::CashFlow(
    const Date& paymentDate,
    double amount
)
    : paymentDate_(paymentDate),
      amount_(amount)
{
    if (!std::isfinite(amount)) {
        throw std::invalid_argument(
            "Cash flow amount must be finite"
        );
    }
}

const Date& CashFlow::paymentDate() const {
    return paymentDate_;
}

double CashFlow::amount() const {
    return amount_;
}

} // namespace fi
