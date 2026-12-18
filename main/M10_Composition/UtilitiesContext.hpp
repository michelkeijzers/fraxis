// @file UtilitiesContext.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <memory>

namespace M90
{
    namespace Algorithm
    {
        class IAlgorithm;
    }

    namespace Assert
    {
        class IAssert;
    }

    namespace Container
    {
        class IContainerUtilities;
    }

    namespace Log
    {
        class ILog;
    }

    namespace Math
    {
        class IMathUtilities;
    }

    namespace String
    {
        class IStringUtilities;
    }

    namespace Time
    {
        class ITimeUtilities;
    }
} // namespace M90

namespace M10
{
    class UtilitiesContext
    {
    public:
        // Do not make = default.
        UtilitiesContext();

        UtilitiesContext(const UtilitiesContext& ) = default;

        UtilitiesContext& operator=(const UtilitiesContext& ) = default;

        UtilitiesContext(UtilitiesContext &&) = default;

        UtilitiesContext& operator=(UtilitiesContext &&) = default;

        // Do not make = default.
        ~UtilitiesContext();

        /// @name Utility setters
        /// @brief Set methods. Some of these methods need e.g. assert or other
        /// utilities, so a single Set methods setting all (just created)
        /// instances is not possible. Also depending on the dependencies, the
        /// order of calling Set methods is important.
        /// @{

        void
        SetAlgorithm(std::unique_ptr<M90::Algorithm::IAlgorithm> algorithm);

        void SetAssert(std::unique_ptr<M90::Assert::IAssert> assert);

        void SetContainerUtilities(
            std::unique_ptr<M90::Container::IContainerUtilities>
                containerUtilities);

        void SetLog(std::unique_ptr<M90::Log::ILog> log);

        void SetMathUtilities(
            std::unique_ptr<M90::Math::IMathUtilities> mathUtilities);

        void SetStringUtilities(
            std::unique_ptr<M90::String::IStringUtilities> stringUtilities);

        void SetTimeUtilities(
            std::unique_ptr<M90::Time::ITimeUtilities> timeUtilities);

        /// @}

        M90::Algorithm::IAlgorithm& GetAlgorithm();

        M90::Assert::IAssert& GetAssert();

        M90::Container::IContainerUtilities& GetContainerUtilities();

        M90::Log::ILog& GetLog();

        M90::Math::IMathUtilities& GetMathUtilities();

        M90::String::IStringUtilities& GetStringUtilities();

        M90::Time::ITimeUtilities& GetTimeUtilities();

    private:
        std::unique_ptr<M90::Algorithm::IAlgorithm> _algorithm;

        std::unique_ptr<M90::Assert::IAssert> _assert;

        std::unique_ptr<M90::Container::IContainerUtilities>
            _containerUtilities;

        std::unique_ptr<M90::Log::ILog> _log;

        std::unique_ptr<M90::Math::IMathUtilities> _mathUtilities;

        std::unique_ptr<M90::String::IStringUtilities> _stringUtilities;

        std::unique_ptr<M90::Time::ITimeUtilities> _timeUtilities;
    };
} // namespace M10
