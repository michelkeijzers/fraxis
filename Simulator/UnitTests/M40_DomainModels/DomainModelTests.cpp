// @file DomainModelTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../main/M40_DomainModels/DomainModel.hpp"
#include "../../../main/M40_DomainModels/IDomainModel.hpp"
#include "../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "M40TestDoubles.hpp"

namespace M40::DomainModelTests
{
    TEST(DomainModelTest, AccessorsReturnConstructorArguments)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        M40::UnitTests::TestDeviceModel deviceModel{ assertion, log, strings };
        M40::DomainModel domainModel{ deviceModel, assertion, log };

        EXPECT_EQ(&domainModel.GetDeviceModel(), &deviceModel);
        EXPECT_EQ(&domainModel.GetAssert(), &assertion);
        EXPECT_EQ(&domainModel.GetLog(), &log);
    }

    TEST(DomainModelTest, IsUsableThroughIDomainModel)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        M40::UnitTests::TestDeviceModel deviceModel{ assertion, log, strings };
        M40::DomainModel implementation{ deviceModel, assertion, log };
        M40::IDomainModel& domainModel = implementation;

        EXPECT_EQ(&domainModel.GetDeviceModel(), &deviceModel);
        EXPECT_EQ(&domainModel.GetAssert(), &assertion);
        EXPECT_EQ(&domainModel.GetLog(), &log);
    }
}
