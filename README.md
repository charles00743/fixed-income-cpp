# Fixed Income Pricing & Risk Engine

A modern C++20 quantitative finance library for fixed income pricing, yield curve construction, and interest rate risk analytics.

The project aims to implement core quantitative finance models and numerical algorithms from scratch, with an emphasis on modern C++ design, numerical accuracy, modularity, and automated testing.

## Current Features

- Financial date management using C++20 chrono
- Day count conventions: ACT/360, ACT/365F and 30E/360
- Cash flow representation and discounting
- Zero-coupon yield curve representation
- Linear interpolation and flat extrapolation
- Discount factor and forward rate calculation
- Zero-coupon bond pricing
- Basic portfolio valuation using dynamic polymorphism
- Automated unit testing with GoogleTest

## Technology Stack

- C++20
- STL
- CMake
- GoogleTest
- Git and GitHub

## Project Structure

| Directory | Description |
|---|---|
| include/ | Public C++ headers |
| src/ | Core library implementations |
| examples/ | Pricing demonstrations |
| tests/ | Automated unit tests |
| data/ | Market data |
| benchmarks/ | Performance benchmarks |
| bindings/ | Future Python bindings |
| python/ | Future analytics dashboard |

## Build and Run

```bash
brew install cmake googletest

cmake -S . -B build
cmake --build build

./build/fixed_income_demo
```

## Run Tests

```bash
ctest --test-dir build --output-on-failure
```

## Development Roadmap

- [x] Financial core infrastructure
- [x] Date and day count conventions
- [x] Cash flow representation
- [x] Yield curve interpolation
- [x] Zero-coupon bond pricing
- [ ] Yield curve bootstrapping
- [ ] Multi-curve framework
- [ ] Fixed and floating rate bond pricing
- [ ] FRA and interest rate swap pricing
- [ ] European swaption pricing
- [ ] DV01 and bucketed PV01
- [ ] Portfolio risk and scenario analysis
- [ ] QuantLib cross-validation
- [ ] Python bindings and interactive dashboard

## Disclaimer

This project is developed for educational and quantitative research purposes. It currently uses synthetic market data and simplified financial conventions and is not intended for production trading or risk management.