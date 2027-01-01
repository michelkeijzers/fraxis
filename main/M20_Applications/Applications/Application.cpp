// @file Application.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Application.hpp"
#include "../Inputs/InputManager.hpp"
#include "../../M20_Applications/Applications/ApplicationsInfo.hpp"
#include "../../M40_DomainModels/I2c/Lcd2004/Lcd2004DomainModelConstants.hpp"
#include "../../M60_DeviceDrivers/I2c/Lcd2004/Lcd2004DeviceDriver.hpp"
#include "../../M90_Utilities/String/IStringUtilities.hpp"

namespace M20::Applications
{
    Application::Application(
        EApplicationId applicationId,
        Send& send,
        M80::RandomService::IRandomService& randomService,
        M90::String::IStringUtilities& stringUtilities)
    :
        _applicationId(applicationId), 
        _send(send),
        _randomService(randomService),
        _stringUtilities(stringUtilities),
        _state(IApplication::EState::Idle), 
        _isFavorite(false),
        _numberOfStarts(0), 
        _lastStartTime(0),
        _volumeFactorPercentage(100),
        _brightnessFactorPercentage(100),
        _soundEnabled(true)
    {
        // No functionality required.
    }

    M80::RandomService::IRandomService& Application::GetRandom()
    {
        return _randomService;
    }

    std::optional<uint32_t> Application::GetPendingHighscore() const
    {
        return std::nullopt;
    }

    Send& Application::GetSend()
    {
        return _send;
    }

    void Application::SetInputManager(Inputs::InputManager* inputManager)
    {
        _inputManager = inputManager;
    }

    uint8_t Application::GetVolumeFactorPercentage() const
    {
        return _volumeFactorPercentage;
    }

    uint8_t Application::GetBrightnessFactorPercentage() const
    {
        return _brightnessFactorPercentage;
    }

    bool Application::IsSoundEnabled() const
    {
        return _soundEnabled;
    }

    void Application::SetVolumeFactorPercentage(uint8_t percentage)
    {
        _volumeFactorPercentage = (percentage > 200U) ? 200U : percentage;
    }

    void Application::SetBrightnessFactorPercentage(uint8_t percentage)
    {
        _brightnessFactorPercentage = (percentage > 200U) ? 200U : percentage;
    }

    void Application::SetSoundEnabled(bool enabled)
    {
        _soundEnabled = enabled;
    }

    bool Application::SetInput(
        M30::Types::EInputId inputId,
        const Inputs::InputSettings& settings)
    {
        return (_inputManager != nullptr) &&
            _inputManager->SetInput(inputId, settings);
    }

    bool Application::SetInputs(
        std::span<const Inputs::InputSettings> settings)
    {
        return (_inputManager != nullptr) &&
            _inputManager->SetInputs(settings);
    }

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

    EApplicationId Application::GetApplicationId() const { return _applicationId; }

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
        send.Line(
            0, 
            _stringUtilities.LeftAlign(
                ApplicationsInfo::GetNameById(_applicationId),
                M40::I2c::Lcd2004DomainModelConstants::LINE_WIDTH));
        send.Line(1, 
            _stringUtilities.LeftAlign("", M40::I2c::Lcd2004DomainModelConstants::LINE_WIDTH));
        send.Line(
            2, _stringUtilities.LeftAlign("", M40::I2c::Lcd2004DomainModelConstants::LINE_WIDTH));
        send.Line(
            3, _stringUtilities.LeftAlign("", M40::I2c::Lcd2004DomainModelConstants::LINE_WIDTH));
    }
} // namespace M20::Applications
