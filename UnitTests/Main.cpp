// @file Main.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"

#include <exception>
#include <iostream>

int main()
{
    int failedTests = 0;

    for (const auto& testCase : ut::Registry())
    {
        ut::CurrentFailed() = false;

        try
        {
            testCase.function();
        }
        catch (const std::exception& exception)
        {
            std::cout << "         " << exception.what() << std::endl;
        }
        catch (...)
        {
            std::cout << "         unknown exception" << std::endl;
            ut::CurrentFailed() = true;
        }

        if (ut::CurrentFailed())
        {
            ++failedTests;
            std::cout << "[ FAIL ] " << testCase.suite << "." << testCase.name << std::endl;
        }
        else
        {
            std::cout << "[   OK ] " << testCase.suite << "." << testCase.name << std::endl;
        }
    }

    const auto total = static_cast<int>(ut::Registry().size());
    std::cout << total << " tests, " << (total - failedTests) << " passed, "
              << failedTests << " failed" << std::endl;

    return (failedTests == 0) ? 0 : 1;
}
