// @file TestFramework.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only
//
// Minimal dependency-free unit test framework used by the host unit tests.

#pragma once

#include <cstdio>
#include <stdexcept>
#include <string>
#include <vector>

namespace ut
{
    struct TestCase
    {
        const char* suite;
        const char* name;
        void (*function)();
    };

    inline std::vector<TestCase>& Registry()
    {
        static std::vector<TestCase> registry;
        return registry;
    }

    inline bool& CurrentFailed()
    {
        static bool failed = false;
        return failed;
    }

    [[noreturn]] inline void ReportFailure(const std::string& message)
    {
        CurrentFailed() = true;
        throw std::runtime_error(message);
    }
}

#define UT_CONCAT_IMPL(a, b) a##b
#define UT_CONCAT(a, b) UT_CONCAT_IMPL(a, b)

/// @brief Defines a unit test. Usage: TEST(SuiteName, TestName) { ... }
#define TEST(suite, name) \
    static void UT_CONCAT(UT_CONCAT(ut_fn_, suite), name)(); \
    [[maybe_unused]] static const bool UT_CONCAT(UT_CONCAT(ut_reg_, suite), name) = [] { \
        ::ut::Registry().push_back( \
            {#suite, #name, &UT_CONCAT(UT_CONCAT(ut_fn_, suite), name)}); \
        return true; \
    }(); \
    static void UT_CONCAT(UT_CONCAT(ut_fn_, suite), name)()

/// @brief Checks that the condition holds.
#define CHECK(condition) \
    do { \
        if (!(condition)) \
        { \
            ::ut::ReportFailure( \
                std::string(__FILE__) + ":" + std::to_string(__LINE__) + \
                ": CHECK(" #condition ") failed"); \
        } \
    } while (false)

/// @brief Checks that two arithmetic values are equal.
#define CHECK_EQ(actual, expected) \
    do { \
        if (!((actual) == (expected))) \
        { \
            ::ut::ReportFailure( \
                std::string(__FILE__) + ":" + std::to_string(__LINE__) + \
                ": CHECK_EQ(" #actual ", " #expected ") failed: " + \
                std::to_string(static_cast<long long>(actual)) + " != " + \
                std::to_string(static_cast<long long>(expected))); \
        } \
    } while (false)
