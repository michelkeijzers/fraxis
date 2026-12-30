// @file UtilitiesContextTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "M10_Composition/UtilitiesContext.hpp"
#include "M90_Utilities/Algorithm/Algorithm.hpp"
#include "M90_Utilities/Container/ContainerUtilities.hpp"
#include "M90_Utilities/Math/MathUtilities.hpp"
#include "M90_Utilities/Time/TimeUtilities.hpp"
#include <memory>
#include <utility>

namespace
{
    TEST(M10UtilitiesContext, SettersStoreInstances)
    {
        M10::UtilitiesContext context;

        auto algorithm = std::make_unique<M90::Algorithm::Algorithm>();
        auto containerUtilities =
            std::make_unique<M90::Container::ContainerUtilities>();
        auto mathUtilities = std::make_unique<M90::Math::MathUtilities>();
        auto timeUtilities = std::make_unique<M90::Time::TimeUtilities>();
        auto assertMock = std::make_unique<ut::MockAssert>();
        auto logMock = std::make_unique<ut::MockLog>();
        auto stringUtilities = std::make_unique<ut::MockStringUtilities>();

        M90::Algorithm::IAlgorithm* algorithmPtr = algorithm.get();
        M90::Container::IContainerUtilities* containerUtilitiesPtr =
            containerUtilities.get();
        M90::Math::IMathUtilities* mathUtilitiesPtr = mathUtilities.get();
        M90::Time::ITimeUtilities* timeUtilitiesPtr = timeUtilities.get();
        ut::MockAssert* assertPtr = assertMock.get();
        ut::MockLog* logPtr = logMock.get();
        ut::MockStringUtilities* stringUtilitiesPtr = stringUtilities.get();

        context.SetAlgorithm(std::move(algorithm));
        context.SetContainerUtilities(std::move(containerUtilities));
        context.SetMathUtilities(std::move(mathUtilities));
        context.SetTimeUtilities(std::move(timeUtilities));
        context.SetAssert(std::move(assertMock));
        context.SetLog(std::move(logMock));
        context.SetStringUtilities(std::move(stringUtilities));

        CHECK(&context.GetAlgorithm() == algorithmPtr);
        CHECK(&context.GetContainerUtilities() == containerUtilitiesPtr);
        CHECK(&context.GetMathUtilities() == mathUtilitiesPtr);
        CHECK(&context.GetTimeUtilities() == timeUtilitiesPtr);
        CHECK(&context.GetAssert() == assertPtr);
        CHECK(&context.GetLog() == logPtr);
        CHECK(&context.GetStringUtilities() == stringUtilitiesPtr);
    }

    TEST(M10UtilitiesContext, SettersReplaceExistingInstances)
    {
        M10::UtilitiesContext context;

        auto first = std::make_unique<M90::Algorithm::Algorithm>();
        auto second = std::make_unique<M90::Algorithm::Algorithm>();
        M90::Algorithm::IAlgorithm* secondPtr = second.get();

        context.SetAlgorithm(std::move(first));
        context.SetAlgorithm(std::move(second));

        CHECK(&context.GetAlgorithm() == secondPtr);
    }

    TEST(M10UtilitiesContext, MoveConstructorPreservesInstances)
    {
        M10::UtilitiesContext context;

        auto algorithm = std::make_unique<M90::Algorithm::Algorithm>();
        M90::Algorithm::IAlgorithm* algorithmPtr = algorithm.get();
        context.SetAlgorithm(std::move(algorithm));

        M10::UtilitiesContext moved(std::move(context));

        CHECK(&moved.GetAlgorithm() == algorithmPtr);
    }
}
