
#pragma once

#include "core/Date.hpp"

namespace fi {

class CashFlow {
public:
    // Constructor
    CashFlow(const Date& paymentDate, double amount);

    // Getters
    const Date& paymentDate() const;

    double amount() const;

private:
    Date paymentDate_;
    double amount_;
};

} // namespace fi
