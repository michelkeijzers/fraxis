// @file ServiceTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "M80_Services/Service.hpp"

namespace
{
    TEST(M80Service, GetAssertReturnsConstructorArgument)
    {
        ut::MockAssert assertMock;
        M80::Service service(assertMock);
        CHECK(&service.GetAssert() == &assertMock);
    }

    TEST(M80Service, IsAnIService)
    {
        ut::MockAssert assertMock;
        M80::Service service(assertMock);
        M80::IService& interface = service;
        (void)interface;
        CHECK(&service.GetAssert() == &assertMock);
    }
}
