
#include "core/Date.hpp"
#include "market/YieldCurve.hpp"
#include "instruments/Instrument.hpp"
#include "instruments/ZeroCouponBond.hpp"

#include <exception>
#include <iomanip>
#include <iostream>
#include <memory>
#include <vector>

int main() {
    try {
        // Valuation date
        const fi::Date today(2026, 12, 14);

        // Synthetic market yield curve
        const fi::YieldCurve curve(
            today,
            {
                0.5, 1.0, 2.0, 3.0,
                5.0, 10.0, 20.0, 30.0
            },
            {
                0.020, 0.021, 0.023, 0.025,
                0.028, 0.030, 0.031, 0.032
            }
        );

        // Create a single zero-coupon bond
        const fi::ZeroCouponBond bond(
            1'000'000.0,
            fi::Date(2031, 12, 14)
        );

        std::cout << std::fixed
                  << std::setprecision(2);

        std::cout << "Fixed Income Pricing Engine\n";
        std::cout << "---------------------------\n";

        std::cout << "\nSingle Bond Valuation\n";

        std::cout << "Instrument: "
                  << bond.name() << '\n';

        std::cout << "Notional: EUR "
                  << bond.notional() << '\n';

        std::cout << "Maturity: "
                  << bond.maturityDate().toString()
                  << '\n';

        std::cout << "NPV: EUR "
                  << bond.npv(curve) << '\n';

        // Create a portfolio of instruments
        std::vector<
            std::unique_ptr<fi::Instrument>
        > portfolio;

        portfolio.push_back(
            std::make_unique<fi::ZeroCouponBond>(
                1'000'000.0,
                fi::Date(2027, 12, 14)
            )
        );

        portfolio.push_back(
            std::make_unique<fi::ZeroCouponBond>(
                2'000'000.0,
                fi::Date(2031, 12, 14)
            )
        );

        portfolio.push_back(
            std::make_unique<fi::ZeroCouponBond>(
                3'000'000.0,
                fi::Date(2036, 12, 14)
            )
        );

        // Calculate portfolio valuation
        double totalNPV = 0.0;

        std::cout << "\nPortfolio Valuation\n";

        std::cout
            << std::left
            << std::setw(24) << "Instrument"
            << std::setw(15) << "Maturity"
            << std::right
            << std::setw(18) << "NPV (EUR)"
            << '\n';

        for (const auto& instrument : portfolio) {
            const double pv =
                instrument->npv(curve);

            totalNPV += pv;

            std::cout
                << std::left
                << std::setw(24)
                << instrument->name()
                << std::setw(15)
                << instrument->maturityDate().toString()
                << std::right
                << std::setw(18)
                << pv
                << '\n';
        }

        std::cout << "\nTotal Portfolio NPV: EUR "
                  << totalNPV << '\n';

    } catch (const std::exception& e) {
        std::cerr << "Error: "
                  << e.what() << '\n';

        return 1;
    }

    return 0;
}
