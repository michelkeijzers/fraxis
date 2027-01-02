# SIMULATOR

## Goal

Describe the software side of the Fraxis simulator. The simulator runs the same application, device model and device driver code as the ESP32 firmware, but uses host services and a visual front end.

## Layers

| Layer | Module | Description |
| -- | -- | -- |
| Windows Simulator | M70 | Desktop application for Windows. Uses GDI for drawing and `waveOut` for audio. Entry point is `GdiSimulator`. |
| Android Simulator | M71 | Native shared library for Android. Uses a Kotlin `SurfaceView` for drawing, AAudio for audio and a JNI bridge. Kotlin UI and Gradle project are in `Simulator/Android`. |
| Shared Simulator | M72 | Platform independent screen, components, touch router, audio waveform and dimensions. Used by both simulator backends. |

The simulator uses the `Host*` services in M80 and M81. The ESP32 firmware uses the `Esp*` services. Both simulators use the same device models (M50), device drivers (M60) and application code (M20 and M27).

## Screen updates

- `SimulatorScreen` draws the enclosure and all components through `ISimulatorCanvas`.
- The Windows simulator uses a timer of 17 ms and redraws the full screen every tick.
- The Android simulator calls `AndroidSimulator::Render()` from a `Choreographer` frame callback and redraws the full screen every frame.
- The device drivers update the device models. The simulator reads the models during each full redraw, so update notifications are not needed.

## Audio

- `SimBuzzerAudio` runs in its own thread. It reads the PWM service and uses `PassiveBuzzerWaveform` to generate a 16-bit mono square wave.
- On Windows, `WindowsAudioOutput` plays the samples through `waveOut` (WinMM).
- On Android, `AndroidAudioOutput` plays the samples through AAudio.

## Input

- `SimulatorTouchRouter` sends mouse or touch input to the system button and the two Atari joysticks.
- On Windows, `GdiSimulator` maps keyboard keys to the joystick switches and the system button.
- On Android, `AndroidInputMapper` maps touch positions to simulator coordinates and maps Android key codes to the joystick switches and the system button.

## Storage

- `HostNvsService` stores data in the `Storage` directory by default.
- The Android app passes its `filesDir` as the base path through `AndroidBuilder` and `HostNvsService::SetBasePath()`.

## Android build

See [Simulator/Android/README.md](../../../Simulator/Android/README.md). The NDK CMake build includes M71, M72, the Host services and the other platform independent production sources.

## Diagrams

- [M70 Windows Simulator Layer](M70_windows_simulator_layer.puml)
- [M71 Android Simulator Layer](M71_android_simulator_layer.puml)
- [M72 Shared Simulator Layer](M72_shared_simulator_layer.puml)
- [Simulator Update Sequence](Simulator_update_sequence.puml)

## See also

- [Modules](../Framework/Modules.md)
- [Passive Buzzer](PassiveBuzzer.md)
- [LCD2004](Lcd2004.md)
