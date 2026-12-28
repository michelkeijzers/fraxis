// @file RtosServicesTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include "M81_RtosServices/RtosService/RtosService.hpp"
#include "M81_RtosServices/RtosTask/RtosTask.hpp"

namespace
{
    TEST(M81RtosQueue, GetAssertReturnsConstructorArgument)
    {
        ut::MockAssert assertMock;
        M81::RtosQueue::RtosQueue rtosQueue(assertMock);
        CHECK(&rtosQueue.GetAssert() == &assertMock);
    }

    TEST(M81RtosQueue, ImplementsRtosQueueInterface)
    {
        ut::MockAssert assertMock;
        M81::RtosQueue::RtosQueue rtosQueue(assertMock);
        M81::RtosQueue::IRtosQueue& interface = rtosQueue;
        CHECK_EQ(interface.MessagesWaiting(), 0u);
    }

    TEST(M81RtosQueue, IsAM80Service)
    {
        ut::MockAssert assertMock;
        M81::RtosQueue::RtosQueue rtosQueue(assertMock);
        M80::Service& service = rtosQueue;
        CHECK(&service.GetAssert() == &assertMock);
    }

    TEST(M81RtosService, GetAssertReturnsConstructorArgument)
    {
        ut::MockAssert assertMock;
        M81::RtosService::RtosService rtosService(assertMock);
        CHECK(&rtosService.GetAssert() == &assertMock);
    }

    TEST(M81RtosService, IsAM80Service)
    {
        ut::MockAssert assertMock;
        M81::RtosService::RtosService rtosService(assertMock);
        M80::Service& service = rtosService;
        CHECK(&service.GetAssert() == &assertMock);
    }

    TEST(M81RtosTask, GetAssertReturnsConstructorArgument)
    {
        ut::MockAssert assertMock;
        M81::RtosTask::RtosTask rtosTask(assertMock);
        CHECK(&rtosTask.GetAssert() == &assertMock);
    }

    TEST(M81RtosTask, IsAM80Service)
    {
        ut::MockAssert assertMock;
        M81::RtosTask::RtosTask rtosTask(assertMock);
        M80::Service& service = rtosTask;
        CHECK(&service.GetAssert() == &assertMock);
    }
}
