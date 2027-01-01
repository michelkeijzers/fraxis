// @file ApplicationsFactoryTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "TestSupport.hpp"
#include "../../../main/M20_Applications/ApplicationArena.hpp"
#include "../../../main/M20_Applications/ApplicationsFactory.hpp"
#include "../../../main/M21_Games/Pong/Pong.hpp"
#include "../../../main/M22_Demos/ColorPatterns/ColorPatterns.hpp"
#include "../../../main/M24_Utilities/AutoRun/AutoRun.hpp"
#include <stdexcept>

namespace M20::ApplicationsFactoryTests
{
    using M20::Applications::EApplicationId;
    using M20::UnitTests::SendFixture;
    using M20::UnitTests::ThrowingAssert;

    TEST(ApplicationsFactoryTest, CreateMenuReturnsEmptyResult)
    {
        SendFixture fixture;
        M20::ApplicationArena arena;

        const auto result = M20::ApplicationsFactory::Create(
            EApplicationId::Menu,
            fixture.send,
            arena,
            fixture.randomService,
            fixture.assertion,
            fixture.strings,
            fixture.highscoresRepository);

        EXPECT_EQ(result.application, nullptr);
        EXPECT_EQ(result.destroyFunction, nullptr);
    }

    TEST(ApplicationsFactoryTest, CreatePongConstructsPongInArena)
    {
        SendFixture fixture;
        M20::ApplicationArena arena;

        const auto result = M20::ApplicationsFactory::Create(
            EApplicationId::Pong,
            fixture.send,
            arena,
            fixture.randomService,
            fixture.assertion,
            fixture.strings,
            fixture.highscoresRepository);

        ASSERT_NE(result.application, nullptr);
        EXPECT_NE(dynamic_cast<M21::Pong::Pong*>(result.application), nullptr);
        EXPECT_EQ(
            reinterpret_cast<uint8_t*>(result.application),
            arena.GetMemory().data());
        EXPECT_EQ(
            result.destroyFunction,
            &M20::ApplicationsFactory::DestroyApplication<M21::Pong::Pong>);

        result.destroyFunction(result.application);
    }

    TEST(ApplicationsFactoryTest, CreateAutoRunConstructsAutoRunInArena)
    {
        SendFixture fixture;
        M20::ApplicationArena arena;

        const auto result = M20::ApplicationsFactory::Create(
            EApplicationId::AutoRun,
            fixture.send,
            arena,
            fixture.randomService,
            fixture.assertion,
            fixture.strings,
            fixture.highscoresRepository);

        ASSERT_NE(result.application, nullptr);
        EXPECT_NE(
            dynamic_cast<M24::AutoRun::AutoRun*>(result.application), nullptr);
        EXPECT_EQ(
            reinterpret_cast<uint8_t*>(result.application),
            arena.GetMemory().data());
        EXPECT_EQ(
            result.destroyFunction,
            &M20::ApplicationsFactory::DestroyApplication<
                M24::AutoRun::AutoRun>);

        result.destroyFunction(result.application);
    }

    TEST(ApplicationsFactoryTest, CreateColorPatternsConstructsInArena)
    {
        SendFixture fixture;
        M20::ApplicationArena arena;

        const auto result = M20::ApplicationsFactory::Create(
            EApplicationId::ColorPatterns,
            fixture.send,
            arena,
            fixture.randomService,
            fixture.assertion,
            fixture.strings,
            fixture.highscoresRepository);

        ASSERT_NE(result.application, nullptr);
        EXPECT_NE(
            dynamic_cast<M22::ColorPatterns::ColorPatterns*>(
                result.application),
            nullptr);
        EXPECT_EQ(
            reinterpret_cast<uint8_t*>(result.application),
            arena.GetMemory().data());
        EXPECT_EQ(
            result.destroyFunction,
            &M20::ApplicationsFactory::DestroyApplication<
                M22::ColorPatterns::ColorPatterns>);

        result.destroyFunction(result.application);
    }

    TEST(ApplicationsFactoryTest, CreateRejectsIllegalApplicationId)
    {
        SendFixture fixture;
        M20::ApplicationArena arena;
        ThrowingAssert assertion;

        EXPECT_THROW(
            static_cast<void>(M20::ApplicationsFactory::Create(
                static_cast<EApplicationId>(99),
                fixture.send,
                arena,
                fixture.randomService,
                assertion,
                fixture.strings,
                fixture.highscoresRepository)),
            std::runtime_error);
        EXPECT_EQ(assertion.failCalls, 1);
    }
}
