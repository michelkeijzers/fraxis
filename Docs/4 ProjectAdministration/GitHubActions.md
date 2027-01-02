# GITHUB ACTIONS

## Introduction

This document lists all GitHub Actions workflows in `.github/workflows`.
It also answers three questions:

- Are all workflows needed?
- Why do the workflows have no order?
- How can fixed installs (KiCad, ESP-IDF, Android SDK) be handled better?

GitHub Actions runs on GitHub-hosted machines.
Each job starts on a new, empty machine.
Nothing that is installed in one job is still there in the next job.

## Overview

All workflows have these triggers unless noted: `push`, `pull_request`, `workflow_dispatch` (manual start).
All workflows have `contents: read` permission unless noted.
All workflows cancel an old run on the same branch when a new run starts (`concurrency`).

| # | Workflow file | Name | Runs on | Main task |
| -: | -- | -- | -- | -- |
| 1 | `unit-tests.yml` | Unit tests | Linux, Windows | Host unit tests, sanitizer tests, simulator Windows tests |
| 2 | `simulator-tests.yml` | Simulator tests | Linux | Simulator tests (Release, Linux) |
| 3 | `visual-studio-build.yml` | Visual Studio build | Windows | Build the Windows simulator |
| 4 | `visual-studio-project-sync.yml` | Visual Studio project sync | Linux | Check that `.vcxproj` file lists are complete |
| 5 | `whitespace-check.yml` | Whitespace check | Linux | Check trailing whitespace in changed files |
| 6 | `diagnostics-monitor-build.yml` | Diagnostics monitor build | Windows | Build the diagnostics monitor and run its test |
| 7 | `esp32-build.yml` | ESP32-S3 build | Linux + container | Build the ESP32-S3 firmware |
| 8 | `kicad-design-rules.yml` | KiCad design rules | Linux | Schematic ERC and PCB DRC checks |
| 9 | `android-build.yml` | Android simulator build | Linux | Build the debug APK; publish a release on `main` |
| 10 | `doxygen.yml` | Doxygen documentation | Linux | Generate HTML docs; deploy to GitHub Pages on `main` |
| 11 | `kicad-image.yml` | KiCad container image | Linux | Build the KiCad 10 container image and push it to GHCR |

## Workflow descriptions

### 1. Unit tests (`unit-tests.yml`)

Triggers: `push`, `pull_request`, manual.
Has three jobs. The jobs run in parallel.

**Job `unit-tests`** (Linux, Release):

1. Check out the repository.
2. Configure the host tests with CMake (`UnitTests` folder).
3. Build the tests.
4. Run the tests with `ctest`.

**Job `host-sanitizers`** (Linux, Debug, ASan + UBSan):

1. Check out the repository.
2. Install GoogleTest (`libgtest-dev`).
3. Configure the host tests with `FRAXIS_BUILD_SIMULATOR_TESTS=ON` and `FRAXIS_ENABLE_SANITIZERS=ON`.
4. Build the tests.
5. Run the tests with `ctest`.

**Job `simulator-windows`** (Windows, Debug, x64):

1. Check out the repository.
2. Set up MSBuild.
3. Restore the cached NuGet packages for `Simulator/packages`.
   The cache key uses the hash of the `packages.config` files.
4. Restore the NuGet packages of `Simulator\UnitTests`.
5. Build `Simulator\UnitTests\UnitTests.vcxproj`.
6. Run `UnitTests.exe`.
7. Run `UnitTests.exe` again with `--gtest_shuffle` (fixed seed 0).

### 2. Simulator tests (`simulator-tests.yml`)

Triggers: `pull_request` and manual only. No `push` trigger.

1. Check out the repository.
2. Install GoogleTest (`libgtest-dev`).
3. Configure the simulator tests with CMake (Release, `FRAXIS_BUILD_SIMULATOR_TESTS=ON`).
4. Build the `fraxis_simulator_tests` target.
5. Run the tests with `ctest` (label `simulator`).

### 3. Visual Studio build (`visual-studio-build.yml`)

Triggers: `push`, `pull_request`, manual.

1. Check out the repository.
2. Set up MSBuild.
3. Build `Simulator/Simulator/Simulator.vcxproj` (Debug, x64).

This workflow only compiles. It does not run tests.

### 4. Visual Studio project sync (`visual-studio-project-sync.yml`)

Triggers: `push`, `pull_request`, manual.

1. Check out the repository.
2. Run `scripts/check_vcxproj_sync.py`.

The script checks that the Visual Studio project file lists match the source files.
This prevents "file is missing from the project" errors.

### 5. Whitespace check (`whitespace-check.yml`)

Triggers: `push`, `pull_request`, manual.

1. Check out the repository with full history (`fetch-depth: 0`).
2. Find the changed files of the commit or pull request.
3. Run `scripts/check_trailing_whitespace.py` on the changed files.

It only checks files that changed in this commit or pull request.
It does not check the whole repository again.

### 6. Diagnostics monitor build (`diagnostics-monitor-build.yml`)

Triggers: `push`, `pull_request`, manual.
Has two jobs. The jobs run in parallel.

**Job `build`** (Windows, matrix Debug + Release, x64):

1. Check out the repository.
2. Set up MSBuild.
3. Build `Simulator/DiagnosticsMonitor/DiagnosticsMonitor.vcxproj`.

**Job `test`** (Windows):

1. Check out the repository.
2. Set up MSBuild.
3. Download and install the com0com virtual serial port driver.
   This creates COM21 and COM22.
   The step checks the SHA256 hash and the driver signature.
4. Build `Simulator\DiagnosticsMonitorTest\DiagnosticsMonitorTest.vcxproj` (Debug, x64).
5. Run `DiagnosticsMonitorTest.exe` with a test data file, COM21 and COM22.
6. Write a PASS/FAIL summary to the GitHub step summary.

### 7. ESP32-S3 build (`esp32-build.yml`)

Triggers: `push`, `pull_request`, manual.
Runs in the container image `espressif/idf:v5.4.1`.
The image has ccache installed and sets `IDF_CCACHE_ENABLE=1`, so the compiler cache is on.

1. Check out the repository.
2. Restore the ccache folder from `/root/.ccache`.
   The cache key uses the hash of `main/**`, `CMakeLists.txt` and `sdkconfig.defaults`.
   The restore key reuses an older ccache when the hash is new. The cache is limited to 250 MB.
3. Source `$IDF_PATH/export.sh`.
4. Run `idf.py set-target esp32s3`.
5. Run `idf.py build`.

This workflow only compiles. It does not upload a firmware file or run tests.

### 8. KiCad design rules (`kicad-design-rules.yml`)

Triggers: `push` and `pull_request` only when `Hardware/Kicad/**`, `.github/docker/kicad/**` or the workflow file changes; manual.
Uses a container image with KiCad 10 already installed.
The image name is `ghcr.io/<owner>/fraxis-kicad:<KICAD_VERSION>-<hash>`.
`<KICAD_VERSION>` and `<hash>` are read from `.github/docker/kicad/Dockerfile`.

1. Check out the repository.
2. Get the KiCad image (no login is needed, the package is public):
   - Try to pull the image.
   - If the pull fails, build the image locally from `.github/docker/kicad`.
3. Run the checks in a container from that image.
   For each `.kicad_pcb` file under `Hardware/Kicad`:
   - Run the electrical rule check (ERC) on the matching schematic.
   - Run the design rule check (DRC) on the PCB.
4. Upload the rule reports as an artifact.

The pull fails in two safe cases:

- The same push to `main` also publishes the image, and the publish job runs in parallel.
- A pull request changes the Dockerfile, so the hash tag is new and not published yet.

In both cases the job builds the image locally and still runs the checks.
KiCad is never installed directly with `apt` in this workflow.

### 9. Android simulator build (`android-build.yml`)

Triggers: `push` on `main` only, `pull_request`, manual.
Has two jobs.

**Job `build`** (Linux):

1. Check out the repository.
2. Set up JDK 17 (Temurin).
3. Restore the cached Gradle folder (`~/.gradle/caches` and `~/.gradle/wrapper`).
   The cache key uses the hash of the Gradle build files and the wrapper properties.
4. Restore the cached Android SDK packages: platform 34, build tools 34.0.0, NDK 26.1.10909125, CMake 3.22.1.
   The cache key contains these versions. Make a new key when a version changes.
5. Install Android SDK packages only when one of the package folders is missing.
   When the cache hit restores all packages, `sdkmanager` does not run.
6. Build the debug APK with Gradle in `Simulator/Android`.
7. Upload the APK as an artifact.

**Job `publish`** (Linux, only on push to `main`, needs `build`):

1. Download the APK artifact.
2. Create or update the GitHub release `v1.0.<run number>` with the APK.
3. Write the download link to the GitHub step summary.

### 10. Doxygen documentation (`doxygen.yml`)

Triggers: `push`, `pull_request`, manual.
Has two jobs.

**Job `generate`** (Linux):

1. Check out the repository.
2. Set up GitHub Pages (only on `main`).
3. Install Doxygen and Graphviz.
4. Generate the HTML documentation with `doxygen Doxyfile`.
5. Upload the HTML as an artifact.
6. Upload the Pages artifact (only on `main`).

**Job `deploy`** (Linux, only on `main`, needs `generate`):

1. Deploy the Pages artifact to GitHub Pages.

### 11. KiCad container image (`kicad-image.yml`)

Triggers: `push` on `main` only when `.github/docker/kicad/**` or the workflow file changes; manual.

1. Check out the repository.
2. Resolve the image name and tags from the Dockerfile:
   - `KICAD_VERSION` from the `ARG KICAD_VERSION=` line.
   - `hash` from the first 12 characters of the SHA256 of the Dockerfile.
3. Set up Docker Buildx.
4. Log in to GitHub Container Registry (GHCR) with the workflow token.
5. Build `.github/docker/kicad/Dockerfile` and push the image:
   - `ghcr.io/<owner>/fraxis-kicad:<version>-<hash>`
   - `ghcr.io/<owner>/fraxis-kicad:<version>`
   - `ghcr.io/<owner>/fraxis-kicad:latest`

The Dockerfile installs Ubuntu 24.04, KiCad 10 from the PPA, symbols and footprints.
It removes `software-properties-common` again after adding the PPA, because no tool needs it at run time.
The image is only rebuilt when the Dockerfile changes, for example for a new KiCad version.

Note: the package `fraxis-kicad` is public, so the design rules job pulls the image without a login.
A new package starts private. If you create a new image name later, make it public in the package
settings, or add a GHCR login to the design rules workflow again.

## Order of the workflows

The workflows have no order between each other. This is normal and correct.

GitHub starts all workflows of a push or pull request at the same time.
Each workflow works on its own copy of the repository.

Rules for order:

- Workflows: start together, no order.
- Jobs in one workflow: run in parallel, unless a job has `needs:`.
- Steps in one job: run from top to bottom. A step starts only when the previous step succeeded.

So the unit tests already run after the build.
In each test job, the build step comes first and the test step comes after it.
If the build fails, the test step does not run.

Only two places need a fixed order, and both use `needs:`:

- `android-build.yml`: `publish` needs `build`.
- `doxygen.yml`: `deploy` needs `generate`.

Would an order between workflows save time? No.
The total time is the time of the slowest workflow.
If you chain the workflows one after the other, the total time becomes the sum of all workflows.
That is slower, not faster.

The workflows also build different things:

- `unit-tests` builds the host test program from `UnitTests/CMakeLists.txt`.
- `esp32-build` builds the ESP32 firmware with `idf.py`.
- `visual-studio-build` builds the Windows simulator `.vcxproj`.
- `android-build` builds the Android APK.

The unit tests do not use the ESP32 firmware, the APK, or the Windows simulator.
There is nothing to wait for.

## Are all workflows needed?

All ten workflows have a clear purpose. None is empty or out of date.

| # | Workflow | Verdict | Remark |
| -: | -- | -- | -- |
| 1 | Unit tests | Needed | Main correctness check. |
| 2 | Simulator tests | Mostly needed | See remark below about overlap with job `host-sanitizers`. |
| 3 | Visual Studio build | Needed | Checks that the Windows simulator target still compiles. It does not test. |
| 4 | Visual Studio project sync | Needed | Cheap. Keeps `.vcxproj` lists correct. |
| 5 | Whitespace check | Useful | Cheap style check on changed files only. |
| 6 | Diagnostics monitor build + test | Needed | Tests the serial diagnostics monitor tool. |
| 7 | ESP32-S3 build | Needed | Main firmware compile check. |
| 8 | KiCad design rules | Needed | Correctly limited to hardware changes. Uses the KiCad 10 container image, with a local build as fallback. |
| 11 | KiCad container image | Needed | Builds the KiCad 10 image once per KiCad version. |
| 9 | Android build | Needed | Builds the APK and publishes releases from `main`. |
| 10 | Doxygen documentation | Needed | Builds the docs site and publishes it from `main`. |

Points to consider:

1. **Overlap between `simulator-tests` and `unit-tests` job `host-sanitizers`.**
   Both install GoogleTest and build the simulator tests.
   `host-sanitizers` builds them in Debug with sanitizers and runs on every push.
   `simulator-tests` builds them in Release, but only on pull requests and manual runs.
   The two checks are not the same (sanitizers vs. Release), so keep both checks.
   But they can be jobs in one workflow, or `simulator-tests` can also run on `push` to `main`.
   A merge to `main` without a pull request does not get the Release simulator check now.
2. **`visual-studio-build` and `unit-tests` job `simulator-windows`.**
   They build different targets (simulator app vs. test program) on Windows.
   Both are useful. The Windows builds are the slowest workflows.
3. **`doxygen` runs the full doc build on every push and pull request.**
   The artifact upload also runs for all branches.
   That is fine, but the upload is not needed on pull requests if you do not look at the artifact.
4. **No workflow is clearly unneeded.** To reduce cost, start with the overlap in point 1.

## Fixed installs that never change

The problem: GitHub starts every job on a new machine.
So each job installs KiCad, GoogleTest, Doxygen, the Android SDK packages, and com0com again.
The ESP-IDF install is already handled: the workflow uses the official container image.

Options, from best to simplest:

### 1. Put fixed tools in a container image

This is the clean answer for KiCad and the Android SDK.

- Write a small `Dockerfile` that installs KiCad 10 (or Android SDK + NDK) once.
- Build and push the image to the GitHub Container Registry (GHCR) with a version tag,
  for example `ghcr.io/michelkeijzers/kicad-ci:10.0`.
- In the workflow, add `container: ghcr.io/michelkeijzers/kicad-ci:10.0`.
- Make a new image only when the tool version changes.

Then a run only pulls the image. It does not run `apt-get install` again.
This is the same way `esp32-build.yml` already uses `espressif/idf:v5.4.1`.

For ESP-IDF: keep the container image. Pin the tag, or the digest, so an update cannot surprise you.
The pull time is the only fixed cost. A self-hosted runner with the image already pulled removes it.

### 2. Use a self-hosted runner for heavy fixed tools

If you have a PC or server that runs often, install KiCad, Android SDK, and ESP-IDF on it once.
Then add it as a self-hosted runner for those workflows.
Installs happen once, not per run.
Downside: you must maintain the machine and update the tools yourself.

### 3. Cache what can be cached

`actions/cache` stores folders between runs. It does not store `apt` installs.

Good candidates:

- Android: Gradle cache (`~/.gradle`) and the Android SDK folder.
  Put the SDK version and packages in the cache key.
  If the key matches, the SDK install step is skipped.
- Windows tests: NuGet packages (`Simulator/packages`) for `simulator-windows`.
- ESP32: ccache (`/root/.ccache`). Done in `esp32-build.yml`.
- com0com: the downloaded ZIP file, keyed by URL and SHA256.

Bad candidates:

- `apt-get install libgtest-dev`, `doxygen`, `graphviz`: small and fast. Keep them as they are.
- KiCad: too large for a normal cache. Use a container image.

Always include the tool version in the cache key.
Then a new version gets a new cache automatically. The old cache is not used.

### 4. Keep the path filters

`kicad-design-rules.yml` already runs only when `Hardware/Kicad/**` changes.
That is the biggest time saver: most commits do not touch the hardware, so KiCad never runs.
You can add path filters to other workflows in the same way if needed
(for example, `visual-studio-project-sync` only when source files or `.vcxproj` files change).
But be careful: a skipped required check can block a merge. Keep path filters only where they are safe.

## Sourcery code review on request

Sourcery is an AI code review app on GitHub.
It is not a workflow in this repository, and it has no settings files in the repository.
Its settings are in the Sourcery web dashboard.

By default Sourcery reviews every pull request when it opens and again after every push.
That costs review lines. The Open Source plan has a monthly allowance of 10,000 lines
(lines added plus lines removed).
With the many AI-assisted merges, this allowance runs out fast.
To keep it for reviews you ask for, use a label allowlist.

### One-time setup (Sourcery dashboard)

1. Open https://app.sourcery.ai/dashboard/repo-settings and select `fraxis`.
2. Turn off **Use Organization Settings** for that repo, so the form unlocks.
3. Go to the review settings and set the **Labels** filter to `sourcery-review`.
   This is an allowlist: Sourcery reviews only pull requests that have this label.
4. Apply the settings.

Do not turn off **Enable Sourcery on pull requests**.
That stops automatic reviews, but it also stops on-demand reviews on pull requests.

### Run Sourcery on request

The repository has the label `sourcery-review`.
If it is missing, create it again in the repository labels.

- **With the label:** add `sourcery-review` to the pull request.
  Sourcery starts the review. It removes the label when the review is done.
- **With a comment:** comment `@sourcery-ai review` on the pull request.

A new push does not start a review while the pull request does not have the label.
To run another review, add the label again.
The label resets the re-review counter for that pull request.
A manual review is a full review, so the whole pull request counts against the monthly allowance.
On the Open Source plan, Sourcery skips pull requests with more than 2,500 changed lines.

## Recommendations

1. Keep all workflows. Merge the two simulator test checks into one workflow if you want less files.
2. Add the Release simulator check on push to `main`, or accept that pull requests cover it.
3. KiCad container image: done. `kicad-image.yml` builds it and `kicad-design-rules.yml` uses it.
4. Gradle and Android SDK cache: done. `android-build.yml` uses `actions/cache` for `~/.gradle/caches`, `~/.gradle/wrapper` and the installed Android SDK packages.
5. NuGet cache: done. `unit-tests.yml` job `simulator-windows` uses `actions/cache` for `Simulator/packages`.
6. ESP-IDF cache: done. `esp32-build.yml` caches ccache. Keep the ESP-IDF container image as it is.
7. Do not chain workflows. Parallel runs are faster. Order only steps in a job, and jobs with `needs:`.

## See also

- [TOOLS (CODE ANALYZERS & METRICS)](Tools.md)
- [SHORT TERM](TodoList.md)
- [Project Sizes](ProjectHistory.md)
