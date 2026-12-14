
cmake_minimum_required(VERSION 3.20)

project(
    FixedIncomeEngine
    VERSION 0.1.0
    LANGUAGES CXX
)

# Set the C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compilation commands
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Create the fixed income static library
add_library(
    fixed_income
    STATIC
    src/core/Date.cpp
    src/core/DayCount.cpp
    src/core/CashFlow.cpp
    src/market/YieldCurve.cpp
    src/instruments/ZeroCouponBond.cpp
)
# Configure header search paths
target_include_directories(
    fixed_income
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Enable compiler warnings
target_compile_options(
    fixed_income
    PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

# Create the demo executable
add_executable(
    fixed_income_demo
    examples/main.cpp
)

# Link the library to the executable
target_link_libraries(
    fixed_income_demo
    PRIVATE
    fixed_income
)

# ==========================================
# Unit Testing
# ==========================================

include(CTest)

if(BUILD_TESTING)

    find_package(GTest REQUIRED)

    add_executable(
        fixed_income_tests
        tests/test_date.cpp
        tests/test_daycount.cpp
        tests/test_cashflow.cpp
        tests/test_yieldcurve.cpp
        tests/test_bond.cpp
    )

    target_link_libraries(
        fixed_income_tests
        PRIVATE
        fixed_income
        GTest::gtest_main
    )

    include(GoogleTest)

    gtest_discover_tests(fixed_income_tests)

endif()
