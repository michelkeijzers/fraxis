// @file ButtonStateMachineTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "M20_Applications/Inputs/ButtonStateMachine.hpp"
#include "M20_Applications/Inputs/InputTypes.hpp"

#include <chrono>
#include <initializer_list>
#include <vector>

namespace
{
    using M20::Inputs::ButtonStateMachine;
    using M20::Inputs::EInputEvent;
    using M20::Inputs::EInputKind;
    using M20::Inputs::InputSettings;
    using TimePoint = ButtonStateMachine::TimePoint;

    TimePoint Ms(uint16_t milliseconds)
    {
        return std::chrono::duration_cast<TimePoint>(
            std::chrono::milliseconds(milliseconds));
    }

    std::vector<EInputEvent> Events(const ButtonStateMachine& machine)
    {
        const auto events = machine.GetEvents();
        return { events.begin(), events.end() };
    }

    void ExpectEvents(
        const ButtonStateMachine& machine,
        std::initializer_list<EInputEvent> expected)
    {
        CHECK(Events(machine) == std::vector<EInputEvent>(expected));
    }

    InputSettings SingleSettings(uint16_t debounceMs = 5)
    {
        InputSettings settings;
        settings.kind = EInputKind::SinglePress;
        settings.debounceMs = debounceMs;
        return settings;
    }

    InputSettings DoubleSettings(
        uint16_t debounceMs = 5,
        uint16_t gapMs = 200)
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

    TEST(InputSettingsTest, DefaultsToValidSinglePress)
    {
        const InputSettings settings;

        CHECK(settings.kind == EInputKind::SinglePress);
        CHECK_EQ(settings.debounceMs, 5u);
        CHECK(settings.IsValid());
    }

    TEST(InputSettingsTest, ValidatesRequiredTimingsPerKind)
    {
        InputSettings settings;
        settings.kind = EInputKind::Disabled;
        settings.debounceMs = 0;
        CHECK(settings.IsValid());

        settings = SingleSettings(0);
        CHECK(settings.IsValid());

        settings = DoubleSettings(5, 0);
        CHECK(!settings.IsValid());
        settings.doublePressGapMs = 1;
        CHECK(settings.IsValid());

        settings = LongSettings(5, 0);
        CHECK(!settings.IsValid());
        settings.longPressStartMs = 1;
        CHECK(settings.IsValid());

        settings = RepeatSettings(5, 0, 1);
        CHECK(!settings.IsValid());
        settings = RepeatSettings(5, 1, 0);
        CHECK(!settings.IsValid());
        settings = RepeatSettings(5, 1, 1);
        CHECK(settings.IsValid());
    }

    TEST(ButtonStateMachineTest, DisabledNeverEmitsOrReportsPressed)
    {
        InputSettings settings;
        settings.kind = EInputKind::Disabled;
        ButtonStateMachine machine(settings);

        machine.Update(false, Ms(0));
        ExpectEvents(machine, {});
        machine.Update(true, Ms(10));
        ExpectEvents(machine, {});
        machine.Update(true, Ms(100));
        ExpectEvents(machine, {});
        CHECK(!machine.IsPressed());
        machine.Update(false, Ms(200));
        ExpectEvents(machine, {});
    }

    TEST(ButtonStateMachineTest, SinglePressDebouncesAndEmitsPressAndRelease)
    {
        ButtonStateMachine machine(SingleSettings(5));

        machine.Update(true, Ms(0));
        ExpectEvents(machine, {});
        CHECK(!machine.IsPressed());

        machine.Update(true, Ms(4));
        ExpectEvents(machine, {});
        CHECK(!machine.IsPressed());

        machine.Update(true, Ms(5));
        CHECK(machine.IsPressed());
        ExpectEvents(machine, { EInputEvent::Pressed });

        machine.Update(false, Ms(10));
        ExpectEvents(machine, {});
        CHECK(machine.IsPressed());

        machine.Update(false, Ms(14));
        ExpectEvents(machine, {});
        CHECK(machine.IsPressed());

        machine.Update(false, Ms(15));
        CHECK(!machine.IsPressed());
        ExpectEvents(machine, { EInputEvent::Released });
    }

    TEST(ButtonStateMachineTest, IgnoresBounceShorterThanDebounce)
    {
        ButtonStateMachine machine(SingleSettings(5));

        machine.Update(true, Ms(0));
        machine.Update(false, Ms(3));
        machine.Update(false, Ms(10));
        ExpectEvents(machine, {});
        CHECK(!machine.IsPressed());

        machine.Update(true, Ms(20));
        machine.Update(true, Ms(24));
        ExpectEvents(machine, {});
        machine.Update(true, Ms(25));
        CHECK(machine.IsPressed());
        ExpectEvents(machine, { EInputEvent::Pressed });
    }

    TEST(ButtonStateMachineTest, InvalidSettingsKeepOldConfiguration)
    {
        ButtonStateMachine machine(SingleSettings(5));
        InputSettings invalid = DoubleSettings(5, 0);

        CHECK(!machine.SetSettings(invalid));

        machine.Update(true, Ms(0));
        machine.Update(true, Ms(5));
        CHECK(machine.IsPressed());
        ExpectEvents(machine, { EInputEvent::Pressed });
    }

    TEST(ButtonStateMachineTest, ValidSettingsResetState)
    {
        ButtonStateMachine machine(SingleSettings(5));
        machine.Update(true, Ms(0));
        machine.Update(true, Ms(5));
        CHECK(machine.IsPressed());

        CHECK(machine.SetSettings(SingleSettings(2)));
        CHECK(!machine.IsPressed());
        machine.Update(false, Ms(10));
        ExpectEvents(machine, {});

        machine.Update(true, Ms(20));
        machine.Update(true, Ms(22));
        CHECK(machine.IsPressed());
        ExpectEvents(machine, { EInputEvent::Pressed });
    }

    TEST(ButtonStateMachineTest, DoublePressEmitsOnSecondStablePress)
    {
        ButtonStateMachine machine(DoubleSettings(5, 200));

        machine.Update(true, Ms(0));
        machine.Update(true, Ms(5));
        ExpectEvents(machine, {});

        machine.Update(false, Ms(10));
        machine.Update(false, Ms(15));
        ExpectEvents(machine, {});

        machine.Update(true, Ms(50));
        machine.Update(true, Ms(55));
        ExpectEvents(machine, { EInputEvent::DoublePress });

        machine.Update(false, Ms(60));
        machine.Update(false, Ms(65));
        ExpectEvents(machine, {});
        CHECK(!machine.IsPressed());
    }

    TEST(ButtonStateMachineTest, DoublePressEmitsSinglePressWhenGapExpires)
    {
        ButtonStateMachine machine(DoubleSettings(5, 200));

        machine.Update(true, Ms(0));
        machine.Update(true, Ms(5));
        machine.Update(false, Ms(20));
        machine.Update(false, Ms(25));
        ExpectEvents(machine, {});

        machine.Update(false, Ms(224));
        ExpectEvents(machine, {});

        machine.Update(false, Ms(225));
        ExpectEvents(machine, { EInputEvent::SinglePress });
    }

    TEST(ButtonStateMachineTest, DoublePressStartsNewGestureAfterDoublePress)
    {
        ButtonStateMachine machine(DoubleSettings(5, 200));

        machine.Update(true, Ms(0));
        machine.Update(true, Ms(5));
        machine.Update(false, Ms(10));
        machine.Update(false, Ms(15));
        machine.Update(true, Ms(20));
        machine.Update(true, Ms(25));
        ExpectEvents(machine, { EInputEvent::DoublePress });
        machine.Update(false, Ms(30));
        machine.Update(false, Ms(35));
        ExpectEvents(machine, {});

        machine.Update(true, Ms(40));
        machine.Update(true, Ms(45));
        ExpectEvents(machine, {});

        machine.Update(false, Ms(50));
        machine.Update(false, Ms(55));
        machine.Update(false, Ms(254));
        ExpectEvents(machine, {});
        machine.Update(false, Ms(255));
        ExpectEvents(machine, { EInputEvent::SinglePress });
    }

    TEST(ButtonStateMachineTest, LongPressEmitsPressedThenLongPressStart)
    {
        ButtonStateMachine machine(LongSettings(5, 1000));

        machine.Update(true, Ms(0));
        machine.Update(true, Ms(5));
        ExpectEvents(machine, { EInputEvent::Pressed });

        machine.Update(true, Ms(1004));
        ExpectEvents(machine, {});

        machine.Update(true, Ms(1005));
        ExpectEvents(machine, { EInputEvent::LongPressStart });

        machine.Update(true, Ms(1500));
        ExpectEvents(machine, {});

        machine.Update(false, Ms(1510));
        machine.Update(false, Ms(1515));
        CHECK(!machine.IsPressed());
        ExpectEvents(machine, { EInputEvent::Released });
    }

    TEST(ButtonStateMachineTest, ShortPressDoesNotEmitLongPressStart)
    {
        ButtonStateMachine machine(LongSettings(5, 1000));

        machine.Update(true, Ms(0));
        machine.Update(true, Ms(5));
        machine.Update(false, Ms(100));
        machine.Update(false, Ms(105));
        ExpectEvents(machine, { EInputEvent::Released });

        machine.Update(false, Ms(2000));
        ExpectEvents(machine, {});
    }

    TEST(ButtonStateMachineTest, RepeatLongPressRepeatsAtInterval)
    {
        ButtonStateMachine machine(RepeatSettings(5, 1000, 200));

        machine.Update(true, Ms(0));
        machine.Update(true, Ms(5));
        ExpectEvents(machine, { EInputEvent::Pressed });

        machine.Update(true, Ms(1005));
        ExpectEvents(machine, {
            EInputEvent::LongPressStart,
            EInputEvent::Repeat
        });

        machine.Update(true, Ms(1204));
        ExpectEvents(machine, {});

        machine.Update(true, Ms(1205));
        ExpectEvents(machine, { EInputEvent::Repeat });

        machine.Update(true, Ms(1405));
        ExpectEvents(machine, { EInputEvent::Repeat });

        machine.Update(false, Ms(1450));
        machine.Update(false, Ms(1455));
        CHECK(!machine.IsPressed());
        ExpectEvents(machine, { EInputEvent::Released });
    }

    TEST(ButtonStateMachineTest, RepeatLongPressDoesNotBurstAfterLateUpdate)
    {
        ButtonStateMachine machine(RepeatSettings(5, 1000, 200));

        machine.Update(true, Ms(0));
        machine.Update(true, Ms(5));
        machine.Update(true, Ms(1005));
        ExpectEvents(machine, {
            EInputEvent::LongPressStart,
            EInputEvent::Repeat
        });

        machine.Update(true, Ms(1900));
        ExpectEvents(machine, { EInputEvent::Repeat });

        machine.Update(true, Ms(2004));
        ExpectEvents(machine, {});

        machine.Update(true, Ms(2005));
        ExpectEvents(machine, { EInputEvent::Repeat });
    }
}
