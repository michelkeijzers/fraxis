// @file LedStripsDomainModelTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "M40_DomainModels/LedStrips/LedStripsDomainModel.hpp"
#include "M90_Utilities/Algorithm/Algorithm.hpp"

namespace
{
    class Fixture
    {
    public:
        Fixture()
        :
            _ws28xxDeviceModels{
                &_ws28xxDeviceModel,
                &_matrixPlayer1DeviceModel,
                &_matrixPlayer2DeviceModel },
            _domainModel(_ws28xxDeviceModels, _deviceModel, _assertMock,
                _logMock, _algorithm)
        {
        }

        ut::MockDeviceModel _deviceModel;
        ut::MockAssert _assertMock;
        ut::MockLog _logMock;
        ut::MockWs28xxDeviceModel _ws28xxDeviceModel;
        ut::MockWs28xxDeviceModel _matrixPlayer1DeviceModel;
        ut::MockWs28xxDeviceModel _matrixPlayer2DeviceModel;
        M90::Algorithm::Algorithm _algorithm;
        std::array<M50::Ws28xx::IWs28xxDeviceModel*, 3> _ws28xxDeviceModels;
        M40::LedStrips::LedStripsDomainModel _domainModel;
    };

    TEST(M40LedStripsDomainModel, DefaultOrientationIsHorizontal)
    {
        Fixture fixture;
        CHECK(fixture._domainModel.GetOrientation() ==
            M30::Types::ELedStripsOrientation::Horizontal);
    }

    TEST(M40LedStripsDomainModel, ConstantsMatchBoardLayout)
    {
        CHECK_EQ(M40::LedStrips::LedStripsDomainModel::NUMBER_OF_LED_STRIPS, 5);
        CHECK_EQ(M40::LedStrips::LedStripsDomainModel::NUMBER_OF_LEDS_PER_LED_STRIP, 72);
        CHECK_EQ(M40::LedStrips::LedStripsDomainModel::NUMBER_OF_LEDS, 360);
    }

    TEST(M40LedStripsDomainModel, SetPixelMapsFirstPixelToIndexZero)
    {
        Fixture fixture;
        fixture._domainModel.SetPixel(
            M30::Types::ELedPanelId::Strips5x72,
            M30::LedStrips::Position(0, 0), M30::LedStrips::Color(10, 20, 30));

        CHECK_EQ(fixture._ws28xxDeviceModel._pixels.size(), 1);
        CHECK_EQ(fixture._ws28xxDeviceModel._pixels[0].index, 0);
        CHECK_EQ(fixture._ws28xxDeviceModel._pixels[0].red, 10);
        CHECK_EQ(fixture._ws28xxDeviceModel._pixels[0].green, 20);
        CHECK_EQ(fixture._ws28xxDeviceModel._pixels[0].blue, 30);
    }

    TEST(M40LedStripsDomainModel, SetPixelMapsEndOfFirstStripForward)
    {
        Fixture fixture;
        fixture._domainModel.SetPixel(
            M30::Types::ELedPanelId::Strips5x72,
            M30::LedStrips::Position(71, 0), M30::LedStrips::Color(1, 2, 3));

        CHECK_EQ(fixture._ws28xxDeviceModel._pixels.size(), 1);
        CHECK_EQ(fixture._ws28xxDeviceModel._pixels[0].index, 71);
    }

    TEST(M40LedStripsDomainModel, SetPixelMapsSecondStripInReverseOrder)
    {
        Fixture fixture;
        fixture._domainModel.SetPixel(
            M30::Types::ELedPanelId::Strips5x72,
            M30::LedStrips::Position(0, 1), M30::LedStrips::Color(1, 2, 3));
        CHECK_EQ(fixture._ws28xxDeviceModel._pixels[0].index, 143);

        fixture._domainModel.SetPixel(
            M30::Types::ELedPanelId::Strips5x72,
            M30::LedStrips::Position(35, 1), M30::LedStrips::Color(1, 2, 3));
        CHECK_EQ(fixture._ws28xxDeviceModel._pixels[1].index, 108);

        fixture._domainModel.SetPixel(
            M30::Types::ELedPanelId::Strips5x72,
            M30::LedStrips::Position(71, 1), M30::LedStrips::Color(1, 2, 3));
        CHECK_EQ(fixture._ws28xxDeviceModel._pixels[2].index, 72);
    }

    TEST(M40LedStripsDomainModel, SetPixelMapsTopStripForward)
    {
        Fixture fixture;
        fixture._domainModel.SetPixel(
            M30::Types::ELedPanelId::Strips5x72,
            M30::LedStrips::Position(5, 4), M30::LedStrips::Color(1, 2, 3));

        CHECK_EQ(fixture._ws28xxDeviceModel._pixels[0].index, 293);
    }

    TEST(M40LedStripsDomainModel, SetBrightnessIsForwardedToDeviceModel)
    {
        Fixture fixture;
        fixture._domainModel.SetBrightness(128);
        CHECK_EQ(fixture._ws28xxDeviceModel._brightness, 128);
    }

    TEST(M40LedStripsDomainModel, SetFrameReadyIsForwardedToDeviceModel)
    {
        Fixture fixture;
        CHECK(!fixture._ws28xxDeviceModel._frameReady);
        fixture._domainModel.SetFrameReady(
            M30::Types::ELedPanelId::Strips5x72);
        CHECK(fixture._ws28xxDeviceModel._frameReady);
    }

    TEST(M40LedStripsDomainModel, GetWs28xxDeviceModelReturnsConstructorArgument)
    {
        Fixture fixture;
        CHECK(&fixture._domainModel.GetWs28xxDeviceModel() ==
            &fixture._ws28xxDeviceModel);
    }
}
