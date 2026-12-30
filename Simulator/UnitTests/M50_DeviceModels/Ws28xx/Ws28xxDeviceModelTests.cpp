// @file Ws28xxDeviceModelTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M50_DeviceModels/Ws28xx/Ws28xxDeviceModel.hpp"
#include "../../../../main/M50_DeviceModels/Ws28xx/IWs28xxDeviceModel.hpp"
#include "../../../../main/M50_DeviceModels/Ws28xx/GrbBufferFiller.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"
#include "../../../../main/M90_Utilities/Assert/Assert.hpp"
#include "../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include <array>
#include <vector>

namespace M50::Ws28xxTests
{
    class Ws28xxDeviceModelTest : public ::testing::Test
    {
    protected:
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
    };

    TEST_F(Ws28xxDeviceModelTest, AllocatesLedBufferAndTracksPixelChanges)
    {
        M50::Ws28xx::Ws28xxDeviceModel implementation{
            2, 60, assertion, log, strings };
        M50::Ws28xx::IWs28xxDeviceModel& model = implementation;

        EXPECT_EQ(model.GetNumberOfLeds(), 2);
        implementation.Initialize();
        ASSERT_NE(model.GetLeds(), nullptr);
        EXPECT_FALSE(implementation.IsDirty());

        model.SetPixel(0, 10, 20, 30);
        EXPECT_TRUE(implementation.IsDirty());
        EXPECT_EQ(model.GetLeds()[0].red, 10);
        EXPECT_EQ(model.GetLeds()[0].green, 20);
        EXPECT_EQ(model.GetLeds()[0].blue, 30);
        implementation.ClearDirty();
        model.SetPixel(0, 10, 20, 30);
        EXPECT_FALSE(implementation.IsDirty());
        model.SetPixel(0, 11, 20, 30);
        EXPECT_TRUE(implementation.IsDirty());
    }

    TEST_F(Ws28xxDeviceModelTest, AppliesGammaAndCurrentLimitOnlyForReadyFrames)
    {
        M50::Ws28xx::Ws28xxDeviceModel implementation{
            2, 20, assertion, log, strings };
        M50::Ws28xx::IWs28xxDeviceModel& model = implementation;
        implementation.Initialize();
        model.SetPixel(0, 255, 255, 255);
        model.SetPixel(1, 0, 128, 1);
        model.SetBrightness(50);

        std::vector<M50::Ws28xx::IWs28xxDeviceModel::RgbStruct> output(2);
        output[0] = { 7, 8, 9 };
        EXPECT_FALSE(model.FillGrbBufferToSend(output));
        EXPECT_EQ(output[0].green, 7);
        EXPECT_EQ(output[0].red, 8);
        EXPECT_EQ(output[0].blue, 9);

        model.SetFrameReady();
        EXPECT_TRUE(model.FillGrbBufferToSend(output));
        EXPECT_LT(output[0].red, 255);
        EXPECT_EQ(output[0].red, output[0].green);
        EXPECT_EQ(output[0].green, output[0].blue);
        EXPECT_EQ(output[1].red, 0);
        EXPECT_GT(output[1].green, output[1].blue);
        EXPECT_TRUE(implementation.IsDirty());

        const auto firstFrame = output;
        EXPECT_FALSE(model.FillGrbBufferToSend(output));
        EXPECT_EQ(output[0].red, firstFrame[0].red);
        EXPECT_EQ(output[0].green, firstFrame[0].green);
        EXPECT_EQ(output[0].blue, firstFrame[0].blue);
    }

    TEST_F(Ws28xxDeviceModelTest, BrightnessControlsCurrentBudgetAndZeroLedFrames)
    {
        M50::Ws28xx::Ws28xxDeviceModel implementation{
            1, 60, assertion, log, strings };
        M50::Ws28xx::IWs28xxDeviceModel& model = implementation;
        implementation.Initialize();
        model.SetPixel(0, 100, 100, 100);
        std::vector<M50::Ws28xx::IWs28xxDeviceModel::RgbStruct> output(1);

        model.SetBrightness(0);
        model.SetFrameReady();
        EXPECT_TRUE(model.FillGrbBufferToSend(output));
        EXPECT_EQ(output[0].red, 0);
        EXPECT_EQ(output[0].green, 0);
        EXPECT_EQ(output[0].blue, 0);

        model.SetBrightness(100);
        model.SetFrameReady();
        EXPECT_TRUE(model.FillGrbBufferToSend(output));
        EXPECT_GT(output[0].red, 0);

        M50::Ws28xx::Ws28xxDeviceModel emptyModel{
            0, 60, assertion, log, strings };
        emptyModel.Initialize();
        emptyModel.SetFrameReady();
        std::vector<M50::Ws28xx::IWs28xxDeviceModel::RgbStruct> emptyOutput;
        EXPECT_TRUE(emptyModel.FillGrbBufferToSend(emptyOutput));
        EXPECT_TRUE(emptyOutput.empty());
    }

    TEST_F(Ws28xxDeviceModelTest, ComparesRgbStructsByValue)
    {
        using RgbStruct = M50::Ws28xx::IWs28xxDeviceModel::RgbStruct;
        const RgbStruct first{ 10, 20, 30 };
        EXPECT_TRUE(M50::Ws28xx::Ws28xxDeviceModel::IsRgbEqual(
            first, RgbStruct{ 10, 20, 30 }));
        EXPECT_FALSE(M50::Ws28xx::Ws28xxDeviceModel::IsRgbEqual(
            first, RgbStruct{ 10, 20, 31 }));
    }

    TEST_F(Ws28xxDeviceModelTest, RejectsUseBeforeInitialization)
    {
        M90::Assert::Assert strictAssertion{ log };
        M90::String::StringUtilities strictStrings{ strictAssertion };
        M50::Ws28xx::Ws28xxDeviceModel implementation{
            1, 60, strictAssertion, log, strictStrings };
        M50::Ws28xx::IWs28xxDeviceModel& model = implementation;

        EXPECT_EQ(model.GetLeds(), nullptr);
        EXPECT_DEATH(model.SetBrightness(10), ".*");
        EXPECT_DEATH(model.SetFrameReady(), ".*");
        EXPECT_DEATH(model.SetPixel(0, 1, 2, 3), ".*");
        std::vector<M50::Ws28xx::IWs28xxDeviceModel::RgbStruct> output(1);
        EXPECT_DEATH(model.FillGrbBufferToSend(output), ".*");
    }

    TEST_F(Ws28xxDeviceModelTest, RejectsBrightnessAboveHundredWhenSendingFrame)
    {
        M90::Assert::Assert strictAssertion{ log };
        M90::String::StringUtilities strictStrings{ strictAssertion };
        M50::Ws28xx::Ws28xxDeviceModel implementation{
            1, 60, strictAssertion, log, strictStrings };
        M50::Ws28xx::IWs28xxDeviceModel& model = implementation;
        implementation.Initialize();

        model.SetBrightness(101);
        model.SetFrameReady();
        std::vector<M50::Ws28xx::IWs28xxDeviceModel::RgbStruct> output(1);
        EXPECT_DEATH(model.FillGrbBufferToSend(output), ".*");
    }
}
