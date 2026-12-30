// @file SettingsStatesTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../TestDoubles.hpp"
#include "../../../../main/M27_Menu/States/SettingsStates.hpp"

#include <chrono>

namespace M27::SettingsStatesTests
{
    using namespace M27::MenuTests;
    using namespace std::chrono;
    using M27::States::SettingsStates;

    TEST(SettingsStatesTest, SyncsNvsOnFirstCheck)
    {
        CommandsFixture fixture;
        SettingsStates settings(fixture.resolver, fixture.time);

        settings.CheckSyncNvsSettings();
        EXPECT_EQ(fixture.commands.syncNvsSettingsCalls, 1);
        EXPECT_EQ(fixture.commands.syncNvsApplicationsInfoCalls, 1);
    }

    TEST(SettingsStatesTest, DoesNotSyncAgainBeforeTenSeconds)
    {
        CommandsFixture fixture;
        SettingsStates settings(fixture.resolver, fixture.time);

        settings.CheckSyncNvsSettings();
        fixture.time.Advance(microseconds(9'999'999));
        settings.CheckSyncNvsSettings();
        EXPECT_EQ(fixture.commands.syncNvsSettingsCalls, 1);
        EXPECT_EQ(fixture.commands.syncNvsApplicationsInfoCalls, 1);

        fixture.time.Advance(microseconds(1));
        settings.CheckSyncNvsSettings();
        EXPECT_EQ(fixture.commands.syncNvsSettingsCalls, 2);
        EXPECT_EQ(fixture.commands.syncNvsApplicationsInfoCalls, 2);
    }

    TEST(SettingsStatesTest, DoesNotSyncAgainRightAfterTenSecondSync)
    {
        CommandsFixture fixture;
        SettingsStates settings(fixture.resolver, fixture.time);

        settings.CheckSyncNvsSettings();
        fixture.time.Advance(microseconds(10'000'000));
        settings.CheckSyncNvsSettings();
        ASSERT_EQ(fixture.commands.syncNvsSettingsCalls, 2);
        ASSERT_EQ(fixture.commands.syncNvsApplicationsInfoCalls, 2);

        fixture.time.Advance(microseconds(1));
        settings.CheckSyncNvsSettings();
        EXPECT_EQ(fixture.commands.syncNvsSettingsCalls, 2);
        EXPECT_EQ(fixture.commands.syncNvsApplicationsInfoCalls, 2);

        fixture.time.Advance(microseconds(9'999'999));
        settings.CheckSyncNvsSettings();
        EXPECT_EQ(fixture.commands.syncNvsSettingsCalls, 3);
        EXPECT_EQ(fixture.commands.syncNvsApplicationsInfoCalls, 3);
    }

    TEST(SettingsStatesTest, EmptyResolverDoesNotSyncOrFail)
    {
        M90::UnitTests::TestAssert assertion;
        TestTimeUtilities time;
        M20::ApplicationCommandsResolver emptyResolver;
        SettingsStates settings(emptyResolver, time);

        time.Advance(microseconds(20'000'000));
        settings.CheckSyncNvsSettings();
        EXPECT_EQ(assertion.failCalls, 0);
    }
}
