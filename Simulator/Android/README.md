# Android simulator

## Requirements

- Android Studio (a recent version that supports Android Gradle plugin 9.5, with the bundled JDK 17).
- Android SDK 34.
- Android NDK (Side by side) and CMake, installed from the Android Studio SDK Manager.
  The build is tested with JDK 17, NDK 26.1.10909125 and CMake 3.22.1.
- `minSdk` is 26 because the simulator uses AAudio.

## Build and run in Android Studio

1. Open `Simulator/Android` as a project.
2. Wait until Gradle sync is ready. Gradle 9.9.4 is downloaded by the wrapper.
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

## Download and update the APK

After each merge to `main`, GitHub Actions builds the debug APK and creates a
new release `v1.0.<run number>` with the APK asset.
The build sets the app version to `1.0.<run number>` and marks the release as
the latest release.
The workflow also runs on pull requests and manual starts, but then it only
uploads the build artifact and does not create a release.
The latest release APK is available at:

https://github.com/michelkeijzers/fraxis/releases/latest/download/fraxis-simulator-debug.apk

GitHub Actions also stores the APK as the `fraxis-simulator-debug-apk` artifact
for each run.
All builds use the same debug key in `Simulator/Android/debug.keystore`, so a
new APK can be installed over the previous version.
If you already installed an older APK with a different debug key, remove that
app once before installing the new APK.

### Install manually on a phone

1. Open the download link above on the Android phone.
2. Download the APK.
3. Open the downloaded file. Allow installation from this source if Android asks.
4. Tap **Install**.

### Automatic updates with Obtainium

1. Install Obtainium on the Android phone from
   `https://github.com/ImranR98/Obtainium/releases`.
2. Allow Obtainium to install unknown apps in the Android settings when asked.
3. Open Obtainium and tap **Add App**.
4. Enter the repository URL `https://github.com/michelkeijzers/fraxis` and add it.
5. In the source options, set the release title filter to `^Android simulator`.
   Leave **Use release title as version string** off.
   Turn on **Verify Latest Tag**.
6. Enable background update checks in Obtainium's settings.
7. Install the app once from Obtainium. This makes Obtainium the install source.
8. When a new merge creates a release, tap the update in Obtainium.
   On Android 12 and newer, Obtainium can install the update in the background
   when background updates are enabled for the app.

Android asks you to confirm the installation when a silent update is not
possible. The build, release and announcement are automatic; the final install
tap stays manual when Android requires it.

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
