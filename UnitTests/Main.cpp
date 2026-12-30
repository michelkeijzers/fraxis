// @file Main.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"

#include <exception>
#include <iostream>
#include <string>
#include <string_view>

int main(int argc, char** argv)
{
    std::string_view filter;
    if (argc > 1)
    {
        filter = argv[1];
    }

    int totalTests = 0;
    int failedTests = 0;

    for (const auto& testCase : ut::Registry())
    {
        const std::string fullName =
            std::string(testCase.suite) + "." + testCase.name;

        if (!filter.empty() && filter != fullName)
        {
            continue;
        }

        ++totalTests;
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
            std::cout << "[ FAIL ] " << fullName << std::endl;
        }
        else
        {
            std::cout << "[   OK ] " << fullName << std::endl;
        }
    }

    if (!filter.empty() && totalTests == 0)
    {
        std::cout << "No test named " << filter << std::endl;
        return 1;
    }

    std::cout << totalTests << " tests, " << (totalTests - failedTests)
              << " passed, " << failedTests << " failed" << std::endl;

    return (failedTests == 0) ? 0 : 1;
}
