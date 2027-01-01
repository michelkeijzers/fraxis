# Android simulator

## Requirements

- Android Studio (Koala or newer, with the bundled JDK 17).
- Android SDK 34.
- Android NDK (Side by side) and CMake, installed from the Android Studio SDK Manager.
  The build is tested with JDK 17, NDK 26.1.10909125 and CMake 3.22.1.
- `minSdk` is 26 because the simulator uses AAudio.

## Build and run in Android Studio

1. Open `Simulator/Android` as a project.
2. Wait until Gradle sync is ready. Gradle 8.7 is downloaded by the wrapper.
3. If the NDK or CMake is missing, open
   **Settings > Languages & Frameworks > Android SDK > SDK Tools**,
   select **NDK (Side by side)** and **CMake**, and apply.
4. Connect an Android device or start an emulator.
5. Select the `app` configuration and press **Run**.

## Build from the command line

From `Simulator/Android`:

```sh
./gradlew assembleDebug
```

On Windows:

```bat
gradlew.bat assembleDebug
```

The APK is written to `app/build/outputs/apk/debug/app-debug.apk`.

If Gradle cannot find the SDK, set `ANDROID_HOME` or create
`local.properties` with `sdk.dir=<path to Android SDK>`.
You can also run `./gradlew installDebug` with a connected device.

## Native build

Gradle runs the NDK build through
`app/src/main/cpp/CMakeLists.txt`. This builds `libfraxis_simulator.so`
with C++20 for `arm64-v8a`, `armeabi-v7a` and `x86_64`.
The app bundles the DSEG7 Classic Regular and Bold fonts for the
seven-segment displays (SIL OFL 1.1; see
`app/src/main/assets/fonts/DSEG-LICENSE.txt`).

The native library includes the Android simulator (`main/M71_AndroidSimulator`),
the shared simulator (`main/M72_SharedSimulator`), the Host services
(`Host*.cpp`) and the other platform independent production sources.
Windows, ESP-IDF and Microsoft Visual Studio files are excluded.
