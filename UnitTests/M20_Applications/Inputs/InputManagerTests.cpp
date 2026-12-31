// @file InputManagerTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "M20_Applications/Inputs/InputManager.hpp"
#include "M20_Applications/Inputs/InputProfiles.hpp"
#include "M20_Applications/Inputs/InputTypes.hpp"

#include <array>
#include <chrono>
#include <initializer_list>
#include <vector>

namespace
{
    using M20::IEventListener;
    using M20::Inputs::EInputEvent;
    using M20::Inputs::EInputKind;
    using M20::Inputs::InputManager;
    using M20::Inputs::InputSettings;
    using EInputId = M30::Types::EInputId;
    using TimePoint = InputManager::TimePoint;

    TimePoint Ms(uint16_t milliseconds)
    {
        return std::chrono::duration_cast<TimePoint>(
            std::chrono::milliseconds(milliseconds));
    }

    struct Event
    {
        EInputId id;
        EInputEvent event;

        bool operator==(const Event& other) const
        {
            return (id == other.id) && (event == other.event);
        }
    };

    class TestInputListener final : public IEventListener
    {
    public:
        void OnJoystickDirectionChanged(
            M30::Types::EJoystickId,
            M30::Types::EJoystickDirection) override
        {
        }

        void OnJoystickButtonChanged(
            M30::Types::EJoystickId,
            bool) override
        {
        }

        void OnSystemButtonChanged(bool) override
        {
        }

        void OnInputEvent(EInputId id, EInputEvent event) override
        {
            events.push_back({ id, event });
        }

        std::vector<Event> events;
    };

    void ExpectEvents(
        const TestInputListener& listener,
        std::initializer_list<Event> expected)
    {
        CHECK(listener.events == std::vector<Event>(expected));
    }

    InputSettings SingleSettings(uint16_t debounceMs = 5)
    {
        InputSettings settings;
        settings.kind = EInputKind::SinglePress;
        settings.debounceMs = debounceMs;
        return settings;
    }

    InputSettings DoubleSettings(uint16_t debounceMs = 5, uint16_t gapMs = 200)
    {
        InputSettings settings;
        settings.kind = EInputKind::DoublePress;
        settings.debounceMs = debounceMs;
        settings.doublePressGapMs = gapMs;
        return settings;
    }

    InputSettings LongSettings(
        uint16_t debounceMs = 5,
        uint16_t longPressStartMs = 1000)
    {
        InputSettings settings;
        settings.kind = EInputKind::LongPress;
        settings.debounceMs = debounceMs;
        settings.longPressStartMs = longPressStartMs;
        return settings;
    }

    InputSettings RepeatSettings(
        uint16_t debounceMs = 5,
        uint16_t longPressStartMs = 1000,
        uint16_t repeatIntervalMs = 200)
    {
        InputSettings settings;
        settings.kind = EInputKind::RepeatLongPress;
        settings.debounceMs = debounceMs;
        settings.longPressStartMs = longPressStartMs;
        settings.repeatIntervalMs = repeatIntervalMs;
        return settings;
    }
}

TEST(InputManagerTest, DefaultSinglePressDebouncesAndSendsPressAndRelease)
{
    TestInputListener listener;
    InputManager manager(listener);
    const EInputId id = EInputId::Player1JoystickButton;

    manager.HandlePhysicalInput(id, true, Ms(0));
    manager.Update(Ms(4));
    CHECK(listener.events.empty());

    manager.Update(Ms(5));
    ExpectEvents(listener, { { id, EInputEvent::Pressed } });

    manager.HandlePhysicalInput(id, false, Ms(10));
    manager.Update(Ms(14));
    CHECK_EQ(listener.events.size(), 1u);

    manager.Update(Ms(15));
    ExpectEvents(listener, {
        { id, EInputEvent::Pressed },
        { id, EInputEvent::Released }
    });
}

TEST(InputManagerTest, DoublePressSendsSinglePressAndDoublePressEvents)
{
    TestInputListener listener;
    InputManager manager(listener);
    const EInputId id = EInputId::Player1JoystickButton;
    CHECK(manager.SetSettings(id, DoubleSettings(5, 200)));

    manager.HandlePhysicalInput(id, true, Ms(0));
    manager.Update(Ms(5));
    manager.HandlePhysicalInput(id, false, Ms(10));
    manager.Update(Ms(15));
    manager.Update(Ms(214));
    CHECK(listener.events.empty());
    manager.Update(Ms(215));
    ExpectEvents(listener, {
        { id, EInputEvent::SinglePress }
    });

    manager.HandlePhysicalInput(id, true, Ms(300));
    manager.Update(Ms(305));
    manager.HandlePhysicalInput(id, false, Ms(310));
    manager.Update(Ms(315));
    manager.HandlePhysicalInput(id, true, Ms(320));
    manager.Update(Ms(325));
    ExpectEvents(listener, {
        { id, EInputEvent::SinglePress },
        { id, EInputEvent::DoublePress }
    });
}

TEST(InputManagerTest, LongPressSendsPressedLongPressStartAndRelease)
{
    TestInputListener listener;
    InputManager manager(listener);
    const EInputId id = EInputId::SystemButton;
    CHECK(manager.SetSettings(id, LongSettings(5, 1000)));

    manager.HandlePhysicalInput(id, true, Ms(0));
    manager.Update(Ms(5));
    manager.Update(Ms(1004));
    ExpectEvents(listener, {
        { id, EInputEvent::Pressed }
    });
    manager.Update(Ms(1005));
    ExpectEvents(listener, {
        { id, EInputEvent::Pressed },
        { id, EInputEvent::LongPressStart }
    });

    manager.HandlePhysicalInput(id, false, Ms(1500));
    manager.Update(Ms(1505));
    ExpectEvents(listener, {
        { id, EInputEvent::Pressed },
        { id, EInputEvent::LongPressStart },
        { id, EInputEvent::Released }
    });
}

TEST(InputManagerTest, RepeatLongPressSendsRepeatEventsAtInterval)
{
    TestInputListener listener;
    InputManager manager(listener);
    const EInputId id = EInputId::Player1JoystickDown;
    CHECK(manager.SetSettings(id, RepeatSettings(5, 1000, 200)));

    manager.HandlePhysicalInput(id, true, Ms(0));
    manager.Update(Ms(5));
    manager.Update(Ms(1005));
    manager.Update(Ms(1204));
    manager.Update(Ms(1205));
    manager.Update(Ms(1405));
    ExpectEvents(listener, {
        { id, EInputEvent::Pressed },
        { id, EInputEvent::LongPressStart },
        { id, EInputEvent::Repeat },
        { id, EInputEvent::Repeat },
        { id, EInputEvent::Repeat }
    });

    manager.HandlePhysicalInput(id, false, Ms(1450));
    manager.Update(Ms(1455));
    CHECK((listener.events.back() == Event{ id, EInputEvent::Released }));
}

TEST(InputManagerTest, InputsAreIndependent)
{
    TestInputListener listener;
    InputManager manager(listener);
    const EInputId first = EInputId::Player1JoystickButton;
    const EInputId second = EInputId::Player2JoystickButton;
    CHECK(manager.SetSettings(first, LongSettings(5, 1000)));
    CHECK(manager.SetSettings(second, LongSettings(5, 1000)));

    manager.HandlePhysicalInput(first, true, Ms(0));
    manager.Update(Ms(5));
    manager.Update(Ms(1005));
    ExpectEvents(listener, {
        { first, EInputEvent::Pressed },
        { first, EInputEvent::LongPressStart }
    });
}

TEST(InputManagerTest, RejectsInvalidSettingsAndInputId)
{
    TestInputListener listener;
    InputManager manager(listener);
    const EInputId id = EInputId::Player1JoystickButton;
    CHECK(manager.SetSettings(id, LongSettings(5, 1000)));

    InputSettings invalid = LongSettings(5, 0);
    CHECK(!manager.SetSettings(id, invalid));
    CHECK(manager.GetSettings(id).longPressStartMs == 1000);

    CHECK(!manager.SetSettings(EInputId::Last, LongSettings(5, 1000)));
    manager.HandlePhysicalInput(EInputId::Last, true, Ms(0));
    manager.Update(Ms(1000));
    CHECK(listener.events.empty());
}

TEST(InputManagerTest, DisabledSettingProducesNoEvents)
{
    TestInputListener listener;
    InputManager manager(listener);
    const EInputId id = EInputId::SystemButton;
    InputSettings disabled;
    disabled.kind = EInputKind::Disabled;
    CHECK(manager.SetSettings(id, disabled));

    manager.HandlePhysicalInput(id, true, Ms(0));
    manager.Update(Ms(1000));
    CHECK(listener.events.empty());
}

TEST(InputManagerTest, ChangingSettingsCancelsPendingTimers)
{
    TestInputListener listener;
    InputManager manager(listener);
    const EInputId id = EInputId::Player1JoystickButton;
    CHECK(manager.SetInput(id, DoubleSettings(5, 200)));

    manager.HandlePhysicalInput(id, true, Ms(0));
    manager.Update(Ms(5));
    manager.HandlePhysicalInput(id, false, Ms(10));
    manager.Update(Ms(15));
    CHECK(listener.events.empty());

    CHECK(manager.SetInput(id, SingleSettings(5)));
    manager.Update(Ms(500));
    CHECK(listener.events.empty());
}

TEST(InputManagerTest, ChangingSettingsWhileHeldIgnoresUntilRelease)
{
    TestInputListener listener;
    InputManager manager(listener);
    const EInputId id = EInputId::Player2JoystickUp;
    CHECK(manager.SetInput(id, SingleSettings(5)));

    manager.HandlePhysicalInput(id, true, Ms(0));
    manager.Update(Ms(5));
    ExpectEvents(listener, { { id, EInputEvent::Pressed } });
    listener.events.clear();

    CHECK(manager.SetInput(id, RepeatSettings(5, 1000, 200)));
    manager.Update(Ms(1005));
    manager.Update(Ms(1205));
    CHECK(listener.events.empty());

    manager.HandlePhysicalInput(id, false, Ms(1300));
    manager.Update(Ms(1305));
    CHECK(listener.events.empty());

    manager.HandlePhysicalInput(id, true, Ms(2000));
    manager.Update(Ms(2005));
    ExpectEvents(listener, { { id, EInputEvent::Pressed } });
    manager.Update(Ms(3005));
    ExpectEvents(listener, {
        { id, EInputEvent::Pressed },
        { id, EInputEvent::LongPressStart },
        { id, EInputEvent::Repeat }
    });
}

TEST(InputManagerTest, Player2UpChangesBetweenSinglePressAndRepeatAtRuntime)
{
    TestInputListener listener;
    InputManager manager(listener);
    CHECK(manager.ResetToMenuProfile());
    const EInputId id = EInputId::Player2JoystickUp;
    CHECK(manager.GetSettings(id).kind == EInputKind::SinglePress);
    CHECK_EQ(manager.GetSettings(id).debounceMs,
        M20::Inputs::InputProfiles::DIRECTION_DEBOUNCE_MS);

    manager.HandlePhysicalInput(id, true, Ms(0));
    manager.Update(Ms(3));
    manager.HandlePhysicalInput(id, false, Ms(10));
    manager.Update(Ms(13));
    ExpectEvents(listener, {
        { id, EInputEvent::Pressed },
        { id, EInputEvent::Released }
    });
    listener.events.clear();

    CHECK(manager.SetInput(id, RepeatSettings(5, 1000, 200)));
    manager.HandlePhysicalInput(id, true, Ms(100));
    manager.Update(Ms(105));
    manager.Update(Ms(1105));
    manager.HandlePhysicalInput(id, false, Ms(1200));
    manager.Update(Ms(1205));
    ExpectEvents(listener, {
        { id, EInputEvent::Pressed },
        { id, EInputEvent::LongPressStart },
        { id, EInputEvent::Repeat },
        { id, EInputEvent::Released }
    });
    listener.events.clear();

    CHECK(manager.SetInput(id, SingleSettings(3)));
    manager.HandlePhysicalInput(id, true, Ms(1300));
    manager.Update(Ms(1303));
    manager.HandlePhysicalInput(id, false, Ms(1310));
    manager.Update(Ms(1313));
    ExpectEvents(listener, {
        { id, EInputEvent::Pressed },
        { id, EInputEvent::Released }
    });
}

TEST(InputManagerTest, SetInputsValidatesGroupAndRestoresMenuProfile)
{
    TestInputListener listener;
    InputManager manager(listener);

    std::array<InputSettings, M20::Inputs::NUMBER_OF_INPUTS> settings =
        M20::Inputs::InputProfiles::GetDefaultSettings();
    settings[static_cast<std::size_t>(EInputId::SystemButton)].kind =
        EInputKind::LongPress;
    settings[static_cast<std::size_t>(EInputId::SystemButton)].longPressStartMs =
        1000;
    CHECK(manager.SetInputs(settings));
    CHECK(manager.GetSettings(EInputId::SystemButton).kind ==
        EInputKind::LongPress);

    settings[static_cast<std::size_t>(EInputId::SystemButton)].longPressStartMs =
        0;
    CHECK(!manager.SetInputs(settings));
    CHECK(manager.GetSettings(EInputId::SystemButton).kind ==
        EInputKind::LongPress);

    std::array<InputSettings, 1> shortSettings{};
    CHECK(!manager.SetInputs(shortSettings));

    CHECK(manager.ResetToMenuProfile());
    CHECK(manager.GetSettings(EInputId::SystemButton).kind ==
        EInputKind::SinglePress);
    CHECK_EQ(manager.GetSettings(EInputId::SystemButton).debounceMs,
        M20::Inputs::InputProfiles::SYSTEM_BUTTON_DEBOUNCE_MS);
}
