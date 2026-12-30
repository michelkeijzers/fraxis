// @file LedStripsDomainModelTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M40_DomainModels/LedStrips/LedStripsDomainModel.hpp"
#include "../../../../main/M90_Utilities/Algorithm/Algorithm.hpp"
#include "../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../M40TestDoubles.hpp"

namespace M40::LedStripsTests
{
    using ELedStripsOrientation = M30::Types::ELedStripsOrientation;
    using ELedPanelId = M30::Types::ELedPanelId;

    class Fixture
    {
    public:
        Fixture()
        :
            strings{ assertion },
            deviceModel{ assertion, log, strings },
            domainModel{
                { &stripsDeviceModel, &matrixPlayer1DeviceModel,
                    &matrixPlayer2DeviceModel },
                deviceModel, assertion, log, algorithm }
        {
        }

        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings;
        M90::Algorithm::Algorithm algorithm;
        M40::UnitTests::TestDeviceModel deviceModel;
        M40::UnitTests::TestWs28xxDeviceModel stripsDeviceModel;
        M40::UnitTests::TestWs28xxDeviceModel matrixPlayer1DeviceModel;
        M40::UnitTests::TestWs28xxDeviceModel matrixPlayer2DeviceModel;
        M40::LedStrips::LedStripsDomainModel domainModel;
    };

    TEST(LedStripsDomainModelTest, ConstantsMatchBoardLayout)
    {
        EXPECT_EQ(M40::LedStrips::LedStripsDomainModel::NUMBER_OF_LED_STRIPS, 5);
        EXPECT_EQ(M40::LedStrips::LedStripsDomainModel::NUMBER_OF_LEDS_PER_LED_STRIP, 72);
        EXPECT_EQ(M40::LedStrips::LedStripsDomainModel::NUMBER_OF_LEDS, 360);
        EXPECT_EQ(M40::LedStrips::LedStripsDomainModel::LED_MATRIX_SIZE, 16);
        EXPECT_EQ(M40::LedStrips::LedStripsDomainModel::LED_MATRIX_NUMBER_OF_LEDS, 256);
        EXPECT_EQ(M40::LedStrips::LedStripsDomainModel::NUMBER_OF_LED_PANELS, 3);
    }

    TEST(LedStripsDomainModelTest, DefaultOrientationIsHorizontal)
    {
        Fixture fixture;

        EXPECT_EQ(fixture.domainModel.GetOrientation(),
            ELedStripsOrientation::Horizontal);
    }

    TEST(LedStripsDomainModelTest, ReturnsDeviceModelForEveryPanel)
    {
        Fixture fixture;

        EXPECT_EQ(&fixture.domainModel.GetWs28xxDeviceModel(),
            &fixture.stripsDeviceModel);
        EXPECT_EQ(&fixture.domainModel.GetWs28xxDeviceModel(ELedPanelId::Strips5x72),
            &fixture.stripsDeviceModel);
        EXPECT_EQ(&fixture.domainModel.GetWs28xxDeviceModel(ELedPanelId::MatrixPlayer1),
            &fixture.matrixPlayer1DeviceModel);
        EXPECT_EQ(&fixture.domainModel.GetWs28xxDeviceModel(ELedPanelId::MatrixPlayer2),
            &fixture.matrixPlayer2DeviceModel);
    }

    TEST(LedStripsDomainModelTest, SetPixelMapsFirstPixelToIndexZero)
    {
        Fixture fixture;

        fixture.domainModel.SetPixel(
            ELedPanelId::Strips5x72,
            M30::LedStrips::Position(0, 0),
            M30::LedStrips::Color(10, 20, 30));

        ASSERT_EQ(fixture.stripsDeviceModel.pixels.size(), 1U);
        EXPECT_EQ(fixture.stripsDeviceModel.pixels[0].index, 0);
        EXPECT_EQ(fixture.stripsDeviceModel.pixels[0].red, 10);
        EXPECT_EQ(fixture.stripsDeviceModel.pixels[0].green, 20);
        EXPECT_EQ(fixture.stripsDeviceModel.pixels[0].blue, 30);
        EXPECT_TRUE(fixture.matrixPlayer1DeviceModel.pixels.empty());
        EXPECT_TRUE(fixture.matrixPlayer2DeviceModel.pixels.empty());
    }

    TEST(LedStripsDomainModelTest, SetPixelMapsEndOfFirstStripForward)
    {
        Fixture fixture;

        fixture.domainModel.SetPixel(
            ELedPanelId::Strips5x72,
            M30::LedStrips::Position(71, 0),
            M30::LedStrips::Color(1, 2, 3));

        ASSERT_EQ(fixture.stripsDeviceModel.pixels.size(), 1U);
        EXPECT_EQ(fixture.stripsDeviceModel.pixels[0].index, 71);
    }

    TEST(LedStripsDomainModelTest, SetPixelMapsSecondStripInReverseOrder)
    {
        Fixture fixture;

        fixture.domainModel.SetPixel(
            ELedPanelId::Strips5x72,
            M30::LedStrips::Position(0, 1),
            M30::LedStrips::Color(1, 2, 3));
        fixture.domainModel.SetPixel(
            ELedPanelId::Strips5x72,
            M30::LedStrips::Position(35, 1),
            M30::LedStrips::Color(1, 2, 3));
        fixture.domainModel.SetPixel(
            ELedPanelId::Strips5x72,
            M30::LedStrips::Position(71, 1),
            M30::LedStrips::Color(1, 2, 3));

        ASSERT_EQ(fixture.stripsDeviceModel.pixels.size(), 3U);
        EXPECT_EQ(fixture.stripsDeviceModel.pixels[0].index, 143);
        EXPECT_EQ(fixture.stripsDeviceModel.pixels[1].index, 108);
        EXPECT_EQ(fixture.stripsDeviceModel.pixels[2].index, 72);
    }

    TEST(LedStripsDomainModelTest, SetPixelMapsTopStripForward)
    {
        Fixture fixture;

        fixture.domainModel.SetPixel(
            ELedPanelId::Strips5x72,
            M30::LedStrips::Position(5, 4),
            M30::LedStrips::Color(1, 2, 3));

        ASSERT_EQ(fixture.stripsDeviceModel.pixels.size(), 1U);
        EXPECT_EQ(fixture.stripsDeviceModel.pixels[0].index, 293);
    }

    TEST(LedStripsDomainModelTest, SetPixelMapsMatrixInSerpentineOrder)
    {
        Fixture fixture;

        fixture.domainModel.SetPixel(
            ELedPanelId::MatrixPlayer1,
            M30::LedStrips::Position(0, 0),
            M30::LedStrips::Color(1, 2, 3));
        fixture.domainModel.SetPixel(
            ELedPanelId::MatrixPlayer1,
            M30::LedStrips::Position(15, 0),
            M30::LedStrips::Color(1, 2, 3));
        fixture.domainModel.SetPixel(
            ELedPanelId::MatrixPlayer1,
            M30::LedStrips::Position(0, 1),
            M30::LedStrips::Color(1, 2, 3));
        fixture.domainModel.SetPixel(
            ELedPanelId::MatrixPlayer1,
            M30::LedStrips::Position(15, 1),
            M30::LedStrips::Color(1, 2, 3));
        fixture.domainModel.SetPixel(
            ELedPanelId::MatrixPlayer1,
            M30::LedStrips::Position(0, 15),
            M30::LedStrips::Color(1, 2, 3));
        fixture.domainModel.SetPixel(
            ELedPanelId::MatrixPlayer1,
            M30::LedStrips::Position(15, 15),
            M30::LedStrips::Color(1, 2, 3));

        ASSERT_EQ(fixture.matrixPlayer1DeviceModel.pixels.size(), 6U);
        EXPECT_EQ(fixture.matrixPlayer1DeviceModel.pixels[0].index, 0);
        EXPECT_EQ(fixture.matrixPlayer1DeviceModel.pixels[1].index, 15);
        EXPECT_EQ(fixture.matrixPlayer1DeviceModel.pixels[2].index, 31);
        EXPECT_EQ(fixture.matrixPlayer1DeviceModel.pixels[3].index, 16);
        EXPECT_EQ(fixture.matrixPlayer1DeviceModel.pixels[4].index, 255);
        EXPECT_EQ(fixture.matrixPlayer1DeviceModel.pixels[5].index, 240);
        EXPECT_TRUE(fixture.stripsDeviceModel.pixels.empty());
        EXPECT_TRUE(fixture.matrixPlayer2DeviceModel.pixels.empty());
    }

    TEST(LedStripsDomainModelTest, SetBrightnessIsForwardedToAllPanels)
    {
        Fixture fixture;

        fixture.domainModel.SetBrightness(128);

        EXPECT_EQ(fixture.stripsDeviceModel.brightness, 128);
        EXPECT_EQ(fixture.matrixPlayer1DeviceModel.brightness, 128);
        EXPECT_EQ(fixture.matrixPlayer2DeviceModel.brightness, 128);
    }

    TEST(LedStripsDomainModelTest, SetFrameReadyIsForwardedToSelectedPanel)
    {
        Fixture fixture;

        fixture.domainModel.SetFrameReady(ELedPanelId::MatrixPlayer2);

        EXPECT_FALSE(fixture.stripsDeviceModel.frameReady);
        EXPECT_FALSE(fixture.matrixPlayer1DeviceModel.frameReady);
        EXPECT_TRUE(fixture.matrixPlayer2DeviceModel.frameReady);
    }
}
