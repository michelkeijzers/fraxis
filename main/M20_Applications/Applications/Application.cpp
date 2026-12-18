// @file Application.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Application.hpp"
#include "../../M60_DeviceDrivers/I2c/Lcd2004/Lcd2004DeviceDriver.hpp"
#include "../../M90_Utilities/String/IStringUtilities.hpp"
#include "../ApplicationsManager.hpp"

namespace M20::Applications
{
    Application::Application(EApplicationId applicationId,
                             M80::RandomService::IRandomService& randomService,
                             M90::String::IStringUtilities& stringUtilities,
                             ApplicationsManager& applicationsManager)
        : _applicationId(applicationId), _randomService(randomService),
          _stringUtilities(stringUtilities),
          _applicationsManager(applicationsManager),
          _state(IApplication::EState::Idle), _isFavorite(false),
          _numberOfStarts(0), _lastStartTime(0)
    {
        // No functionality required.
    }

    M80::RandomService::IRandomService& Application::GetRandom()
    {
        return _randomService;
    }

    ApplicationsManager& Application::GetApplicationsManager()
    {
        return _applicationsManager;
    }

    Send& Application::GetSend() { return _applicationsManager.GetSend(); }

    bool Application::IsFavorite() const { return _isFavorite; }

    void Application::SetFavorite(bool isFavorite) { _isFavorite = isFavorite; }

    uint32_t Application::GetNumberOfStarts() const { return _numberOfStarts; }

    void Application::SetNumberOfStarts(uint32_t numberOfStarts)
    {
        _numberOfStarts = numberOfStarts;
    }

    uint32_t Application::GetLastStartTime() const { return _lastStartTime; }

    void Application::SetLastStartTime(uint32_t lastStartTime)
    {
        _lastStartTime = lastStartTime;
    }

    IApplication::EState Application::GetState() const { return _state; }

    void Application::Start()
    {
        _state = EState::Running;
        DisplayName();
    }

    void Application::Pause() { _state = EState::Paused; }

    void Application::Resume()
    {
        _state = EState::Running;
        DisplayName();
    }

    void Application::Stop() { _state = EState::Idle; }

    void Application::DisplayName()
    {
        using namespace M90::String;

        Send& send = GetSend();
        send.Line(0, _stringUtilities.LeftAlign(
                         ApplicationsInfo::GetNameById(_applicationId),
                         M40::I2c::Lcd2004DomainModel::LINE_WIDTH));
        send.Line(1, _stringUtilities.LeftAlign(
                         "", M40::I2c::Lcd2004DomainModel::LINE_WIDTH));
        send.Line(2, _stringUtilities.LeftAlign(
                         "", M40::I2c::Lcd2004DomainModel::LINE_WIDTH));
        send.Line(3, _stringUtilities.LeftAlign(
                         "", M40::I2c::Lcd2004DomainModel::LINE_WIDTH));
    }
} // namespace M20::Applications
