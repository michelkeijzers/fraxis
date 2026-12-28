// @file DomainModelTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "M40_DomainModels/DomainModel.hpp"

namespace
{
    TEST(M40DomainModel, AccessorsReturnConstructorArguments)
    {
        ut::MockDeviceModel deviceModel;
        ut::MockAssert assertMock;
        ut::MockLog logMock;

        M40::DomainModel domainModel(deviceModel, assertMock, logMock);

        CHECK(&domainModel.GetDeviceModel() == &deviceModel);
        CHECK(&domainModel.GetAssert() == &assertMock);
        CHECK(&domainModel.GetLog() == &logMock);
    }

    TEST(M40DomainModel, IsAnIDomainModel)
    {
        ut::MockDeviceModel deviceModel;
        ut::MockAssert assertMock;
        ut::MockLog logMock;

        M40::DomainModel domainModel(deviceModel, assertMock, logMock);
        M40::IDomainModel& interface = domainModel;

        CHECK(&interface.GetDeviceModel() == &deviceModel);
        CHECK(&interface.GetAssert() == &assertMock);
        CHECK(&interface.GetLog() == &logMock);
    }
}
