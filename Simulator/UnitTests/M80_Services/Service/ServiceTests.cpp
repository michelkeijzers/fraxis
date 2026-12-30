// @file ServiceTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M80_Services/Service.hpp"
#include "../../../../main/M80_Services/IService.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"

namespace M80::ServiceTests
{
    TEST(ServiceTest, GetAssertReturnsConstructorArgument)
    {
        M90::UnitTests::TestAssert assertion;
        M80::Service service(assertion);

        EXPECT_EQ(&service.GetAssert(), &assertion);
    }

    TEST(ServiceTest, IsAnIServiceAndPolymorphicDowncastWorks)
    {
        M90::UnitTests::TestAssert assertion;
        M80::Service service(assertion);
        M80::IService* interface = &service;
        ASSERT_NE(interface, nullptr);

        M80::Service* servicePointer = dynamic_cast<M80::Service*>(interface);
        ASSERT_NE(servicePointer, nullptr);
        EXPECT_EQ(&servicePointer->GetAssert(), &assertion);
    }
}
