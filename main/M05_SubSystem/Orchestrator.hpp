// @file Orchestrator.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once 

#include "../M90_Utilities/Assert/Assert.hpp"

namespace M90::Assert
{
    class IAssert;
}

namespace M10
{
    class Builder;
    class Context;
}

class Orchestrator
{
public:
    explicit Orchestrator(
        M10::Builder& builder);

    Orchestrator(
        const Orchestrator&) = delete;
    
    Orchestrator& operator=(
        const Orchestrator&) = delete;
    
    Orchestrator(
        Orchestrator&&) = delete;
    
    Orchestrator& operator=(
        Orchestrator&&) = delete;
    
    ~Orchestrator() = default;

    void Initialize();

    void StartTasks();

private:
    M10::Builder& _builder;

    M10::Context* _context = nullptr;

#ifdef ASSERTS_ENABLED
    void ValidateDeviceSettings(
        M90::Assert::IAssert& assert) const;
#endif // ASSERTS_ENABLED

    void CreateLinks();

    void LinkDeviceModelsToDeviceDrivers();
    
    void InitializeServices();
    
    void LinkDeviceDriversToServices();
    
    void LinkDeviceDriversToI2sTask();

    void LinkServicesToQueues();

    void InitializeDeviceModels();
    
    void InitializeDevicesDrivers();
    
    void InitializeTasks();
};
