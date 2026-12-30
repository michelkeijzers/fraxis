// @file UtilitiesContextTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../main/M10_Composition/UtilitiesContext.hpp"
#include "../../../main/M90_Utilities/Algorithm/Algorithm.hpp"
#include "../../../main/M90_Utilities/Assert/Assert.hpp"
#include "../../../main/M90_Utilities/Container/ContainerUtilities.hpp"
#include "../../../main/M90_Utilities/Log/Log.hpp"
#include "../../../main/M90_Utilities/Math/MathUtilities.hpp"
#include "../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../../../main/M90_Utilities/Time/TimeUtilities.hpp"
#include "../M90_Utilities/TestDoubles.hpp"
#include <memory>
#include <utility>

namespace M10::CompositionTests
{
    TEST(UtilitiesContextTest, SettersStoreInstances)
    {
        M10::UtilitiesContext context;

        auto algorithm = std::make_unique<M90::Algorithm::Algorithm>();
        auto containerUtilities =
            std::make_unique<M90::Container::ContainerUtilities>();
        auto mathUtilities = std::make_unique<M90::Math::MathUtilities>();
        auto timeUtilities = std::make_unique<M90::Time::TimeUtilities>();
        auto assertMock = std::make_unique<M90::UnitTests::TestAssert>();
        auto logMock = std::make_unique<M90::UnitTests::TestLog>();
        auto stringUtilities =
            std::make_unique<M90::String::StringUtilities>(*assertMock);

        M90::Algorithm::IAlgorithm* algorithmPtr = algorithm.get();
        M90::Container::IContainerUtilities* containerUtilitiesPtr =
            containerUtilities.get();
        M90::Math::IMathUtilities* mathUtilitiesPtr = mathUtilities.get();
        M90::Time::ITimeUtilities* timeUtilitiesPtr = timeUtilities.get();
        M90::Assert::IAssert* assertPtr = assertMock.get();
        M90::Log::ILog* logPtr = logMock.get();
        M90::String::IStringUtilities* stringUtilitiesPtr =
            stringUtilities.get();

        context.SetAlgorithm(std::move(algorithm));
        context.SetContainerUtilities(std::move(containerUtilities));
        context.SetMathUtilities(std::move(mathUtilities));
        context.SetTimeUtilities(std::move(timeUtilities));
        context.SetAssert(std::move(assertMock));
        context.SetLog(std::move(logMock));
        context.SetStringUtilities(std::move(stringUtilities));

        EXPECT_EQ(&context.GetAlgorithm(), algorithmPtr);
        EXPECT_EQ(&context.GetContainerUtilities(), containerUtilitiesPtr);
        EXPECT_EQ(&context.GetMathUtilities(), mathUtilitiesPtr);
        EXPECT_EQ(&context.GetTimeUtilities(), timeUtilitiesPtr);
        EXPECT_EQ(&context.GetAssert(), assertPtr);
        EXPECT_EQ(&context.GetLog(), logPtr);
        EXPECT_EQ(&context.GetStringUtilities(), stringUtilitiesPtr);
    }

    TEST(UtilitiesContextTest, SettersReplaceExistingInstances)
    {
        M10::UtilitiesContext context;

        auto first = std::make_unique<M90::Algorithm::Algorithm>();
        auto second = std::make_unique<M90::Algorithm::Algorithm>();
        M90::Algorithm::IAlgorithm* secondPtr = second.get();

        context.SetAlgorithm(std::move(first));
        context.SetAlgorithm(std::move(second));

        EXPECT_EQ(&context.GetAlgorithm(), secondPtr);
    }

    TEST(UtilitiesContextTest, MoveConstructorPreservesInstances)
    {
        M10::UtilitiesContext context;

        auto algorithm = std::make_unique<M90::Algorithm::Algorithm>();
        M90::Algorithm::IAlgorithm* algorithmPtr = algorithm.get();
        context.SetAlgorithm(std::move(algorithm));

        M10::UtilitiesContext moved(std::move(context));

        EXPECT_EQ(&moved.GetAlgorithm(), algorithmPtr);
    }
}
