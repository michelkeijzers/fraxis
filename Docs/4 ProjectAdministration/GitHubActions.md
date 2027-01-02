# GITHUB ACTIONS

## Introduction

This document lists all GitHub Actions workflows in `.github/workflows`.
It also answers three questions:

- Are all workflows needed?
- Why do the workflows have no order?
- How can fixed installs (KiCad, ESP-IDF, Android SDK) be handled better?

GitHub Actions runs on GitHub-hosted machines.
Each job starts on a new, empty machine.
All jobs pin the runner image: `ubuntu-24.04` for Linux and `windows-2025` for Windows.
Do not use `-latest`. A new `-latest` image can change SDK paths, packages or tools without warning.
Change a pinned image only when you choose to update the workflows.

Do not use `windows-2022`. The Visual Studio projects use platform toolset `v145` (Visual Studio 2026).
`windows-2022` has Visual Studio 2022 only (toolset `v143`), so the Windows builds fail with error MSB8020.
The `windows-2025` image is Windows Server 2025 with Visual Studio 2026.
Nothing that is installed in one job is still there in the next job.

All `uses:` lines pin the action to a full commit SHA, with a comment that shows the release tag.
For example: `actions/checkout@3d3c42e5aac5ba805825da76410c181273ba90b1 # v7.0.1`.
A tag can be moved to another commit. A commit SHA cannot change.
Dependabot updates the pinned actions each week (see Dependabot).

Every job has `timeout-minutes`, so a hung build or test cannot run for up to 6 hours.
The `changes` job stops after 10 minutes.
Test jobs stop after 20 to 45 minutes; `host-sanitizers` is 45 minutes.
Build jobs stop after 30 to 45 minutes; `kicad-image` is 60 minutes.
Style check jobs stop after 10 to 30 minutes.
If a job times out, the job fails. A slow job that needs more time gets a higher value in its workflow file.

## Overview

All workflows have these triggers unless noted: `push`, `pull_request`, `workflow_dispatch` (manual start).
The CodeQL workflow runs on `main` pushes and pull requests, a weekly schedule, and manual start.
The Doxygen workflow runs on `main` pushes and on pull requests that change `Docs/**` or its workflow file.
All workflows have `contents: read` permission unless noted.
All workflows cancel an old run on the same branch when a new run starts (`concurrency`).

| # | Workflow file | Name | Runs on | Main task |
| -: | -- | -- | -- | -- |
| 1 | `unit-tests.yml` | Unit tests | Linux, Windows | Host unit tests, sanitizer tests (with simulator tests), simulator Windows tests |
| 2 | `visual-studio-build.yml` | Visual Studio build | Windows | Build the Windows simulator |
| 3 | `visual-studio-project-sync.yml` | Visual Studio project sync | Linux | Check that `.vcxproj` file lists are complete |
| 4 | `whitespace-check.yml` | Whitespace check | Linux | Check trailing whitespace in changed files |
| 5 | `diagnostics-monitor-build.yml` | Diagnostics monitor build | Windows | Build the diagnostics monitor and run its test |
| 6 | `esp32-build.yml` | ESP32-S3 build | Linux + container | Build the ESP32-S3 firmware |
| 7 | `kicad-design-rules.yml` | KiCad design rules | Linux | Schematic ERC and PCB DRC checks |
| 8 | `android-build.yml` | Android simulator build | Linux | Build the debug APK; publish a release on a manual run from `main` |
| 9 | `doxygen.yml` | Doxygen documentation | Linux | Generate HTML docs for docs changes and `main`; deploy to GitHub Pages on `main` |
| 10 | `kicad-image.yml` | KiCad container image | Linux | Build the KiCad 10 container image and push it to GHCR |
| 11 | `codeql.yml` | CodeQL | Linux | CodeQL security analysis of the C/C++ code |
| 12 | `style-check.yml` | Style checks | Linux | cspell, clang-format and clang-tidy checks on changed lines |
| 13 | `actionlint.yml` | Actionlint | Linux | Check the workflow YAML and shell with actionlint |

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
   This runs both the host unit tests and the simulator tests (label `simulator`),
   all built in Debug with sanitizers.

**Job `simulator-windows`** (Windows, Debug, x64):

1. Check out the repository.
2. Set up MSBuild.
3. Restore the cached NuGet packages for `Simulator/packages`.
   The cache key uses the hash of the `packages.config` files.
4. Restore the NuGet packages of `Simulator\UnitTests` into `Simulator/packages`.
   The folder is no longer in git. A partial `packages` folder in git made NuGet report
   "already installed" and skip the extraction, so the build could not find the package targets.
5. Build `Simulator\UnitTests\UnitTests.vcxproj`.
6. Run `UnitTests.exe`.
7. Run `UnitTests.exe` again with `--gtest_shuffle` (fixed seed 0).

The simulator tests have no separate workflow now.
They run in job `host-sanitizers` (see point 1 below).

### 2. Visual Studio build (`visual-studio-build.yml`)

Triggers: `push`, `pull_request`, manual.

1. Check out the repository.
2. Set up MSBuild.
3. Build `Simulator/Simulator/Simulator.vcxproj` (Debug, x64).

This workflow only compiles. It does not run tests.

### 3. Visual Studio project sync (`visual-studio-project-sync.yml`)

Triggers: `push`, `pull_request`, manual.

1. Check out the repository.
2. Run `scripts/check_vcxproj_sync.py`.

The script checks that the Visual Studio project file lists match the source files.
This prevents "file is missing from the project" errors.

### 4. Whitespace check (`whitespace-check.yml`)

Triggers: `push`, `pull_request`, manual.

1. Check out the repository with full history (`fetch-depth: 0`).
2. Find the changed files of the commit or pull request.
3. Run `scripts/check_trailing_whitespace.py` on the changed files.

It only checks files that changed in this commit or pull request.
It does not check the whole repository again.

### 5. Diagnostics monitor build (`diagnostics-monitor-build.yml`)

Triggers: `push`, `pull_request`, manual.
Has three jobs. The jobs run in parallel.

**Job `diagnostics-monitor-build-debug`** (Windows, Debug, x64) and
**job `diagnostics-monitor-build-release`** (Windows, Release, x64):

1. Check out the repository.
2. Set up MSBuild.
3. Build `Simulator/DiagnosticsMonitor/DiagnosticsMonitor.vcxproj`.

These are two separate jobs, not a matrix.
A skipped matrix job reports no check, so a required matrix check stays pending.

**Job `diagnostics-monitor-test`** (Windows):

1. Check out the repository.
2. Set up MSBuild.
3. Download and install the com0com virtual serial port driver.
   This creates COM21 and COM22.
   The step checks the SHA256 hash and the driver signature.
4. Build `Simulator\DiagnosticsMonitorTest\DiagnosticsMonitorTest.vcxproj` (Debug, x64).
5. Run `DiagnosticsMonitorTest.exe` with a test data file, COM21 and COM22.
6. Write a PASS/FAIL summary to the GitHub step summary.

### 6. ESP32-S3 build (`esp32-build.yml`)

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
6. Print the size report with `idf.py size`.
   The report shows the image size and the DRAM and IRAM use, so growth is visible.
7. Merge the bootloader, partition table and application into one file with
   `idf.py merge-bin -o merged-binary.bin`.
   The command writes `build/merged-binary.bin` (the output path is relative to the build folder).
8. Upload `build/merged-binary.bin` as the artifact `fraxis-esp32s3-firmware`.
   Flash this file at offset 0.

This workflow does not run tests.

### 7. KiCad design rules (`kicad-design-rules.yml`)

Triggers: `push`, `pull_request`, manual. Runs only when the `kicad` area changed (see Path filters).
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

### 8. Android simulator build (`android-build.yml`)

Triggers: `push` on `main` only, `pull_request`, manual.
Has two jobs.

**Job `android-build`** (Linux):

1. Check out the repository.
2. Set up JDK 17 (Temurin).
3. Restore the cached Gradle folder (`~/.gradle/caches` and `~/.gradle/wrapper`).
   The cache key uses the hash of the Gradle build files and the wrapper properties.
4. Restore the cached Android SDK packages: platform 34, build tools 36.0.0, NDK 26.1.10909125, CMake 3.22.1.
   The cache key contains these versions. Make a new key when a version changes.
5. Install Android SDK packages only when one of the package folders is missing.
   When the cache hit restores all packages, `sdkmanager` does not run.
6. Build the debug APK with Gradle in `Simulator/Android`.
7. Upload the APK as an artifact.

The project uses Android Gradle plugin 9.5.3, Gradle 9.9.4, JDK 17, compile and target SDK 34,
build tools 36.0.0, NDK 26.1.10909125 and CMake 3.22.1.
AGP 9.5 uses built-in Kotlin. The project does not apply the `org.jetbrains.kotlin.android` plugin.
It sets `jvmTarget` in the top-level `kotlin` block.

**Job `publish`** (Linux, only on a manual run from `main`, needs `android-build`):

1. Download the APK artifact.
2. Create or update the GitHub release `v1.0.<run number>` with the APK.
3. Write the download link to the GitHub step summary.

A push to `main` builds and tests the APK but does not publish a release.
Doc and test commits no longer create new releases.
To publish, open the workflow in the Actions tab, select `main`, and run `workflow_dispatch` manually.

### 9. Doxygen documentation (`doxygen.yml`)

Triggers: `push` on `main`, `pull_request` that changes `Docs/**` or `.github/workflows/doxygen.yml`, manual.
Has two jobs.

**Job `doxygen-generate`** (Linux):

1. Check out the repository.
2. Set up GitHub Pages (only on `main`).
3. Install Doxygen and Graphviz.
4. Generate the HTML documentation with `doxygen Doxyfile`.
5. Upload the HTML as an artifact.
6. Upload the Pages artifact (only on `main`).

**Job `doxygen-deploy`** (Linux, only on `main`, needs `doxygen-generate`):

1. Deploy the Pages artifact to GitHub Pages.

The workflow uses workflow-level `paths` filters, not the `changes` job.
A push to `main` always runs the build and deploys Pages.
A pull request runs the build only when it changes `Docs/**` or `.github/workflows/doxygen.yml`.
Pull requests that do not change these paths have no `doxygen-generate` check, so this check is not required for `main`.

### 10. KiCad container image (`kicad-image.yml`)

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

### 11. CodeQL (`codeql.yml`)

Triggers: `push` on `main`, `pull_request` on `main`, weekly schedule (Tuesday 04:27 UTC), manual.
This workflow does not use the `changes` job. It always scans the C/C++ code.

1. Check out the repository.
2. Initialize CodeQL for the language `c-cpp` with `build-mode: none`.
   No compile is needed. CodeQL reads the source files directly.
3. Run the CodeQL analysis and upload the results to GitHub code scanning.

Results appear under the repository Security tab and on pull requests.
The job needs `security-events: write` to upload the results.
The analysis also runs each week, so new CodeQL queries find new issues.

The `analyze` check is not a required check for `main`.

### 12. Style checks (`style-check.yml`)

Triggers: `push`, `pull_request`, manual.
Has four jobs. The jobs run in parallel after the `range` job.
The rules come from the files that are already in the repository:
`cspell.json` (spelling), `.clang-format` (format) and `.clang-tidy` (tidy checks).

**Job `range`** (Linux):

1. Check out the repository with full history.
2. Find the base and head commit of this push or pull request.
   On a pull request, the base is the merge base with the target branch.

**Job `spelling`** (Linux):

1. Install cspell.
2. Run `scripts/check_style.py spelling <base> <head>`.
   The script runs cspell on the changed files and reports only unknown words on changed lines.
   Add correct project words to `cspell.json` to fix a report.
   The `cspell.json` file itself is not spell checked.

**Job `format`** (Linux):

1. Install clang-format.
2. Run `git clang-format --diff` on the changed lines.
   The job fails when changed C/C++ lines do not follow `.clang-format`.

**Job `clang-tidy`** (Linux):

1. Install clang-tidy.
2. Configure the host unit tests to write a compile database (`compile_commands.json`).
3. Run `scripts/check_style.py tidy <base> <head> build-tidy`.
   The script runs clang-tidy on changed host C++ source files from the compile database
   (the sources in `UnitTests/CMakeLists.txt`).
   It reports only findings on changed lines, with the rules from `.clang-tidy`.

These jobs check only lines that changed in this push or pull request.
Existing files still have old spelling and style findings.
Do not reformat the whole repository in one change. Fix the changed lines as you work on them.

### 13. Actionlint (`actionlint.yml`)

Triggers: `push`, `pull_request`, manual.

1. Check out the repository.
2. Download the actionlint release `1.7.12` for Linux amd64 and check its SHA256.
   The version and the SHA256 are in the workflow file.
   Change both values to update actionlint.
3. Run `./actionlint` on all workflows in `.github/workflows`.

Actionlint finds common mistakes in workflow YAML, such as bad expressions, unknown
contexts, wrong runner labels and bad shell syntax.
When `shellcheck` is installed, actionlint also runs shellcheck on the `run:` scripts.
The runner image `ubuntu-24.04` includes `shellcheck`.
The workflow is fast and has no path filter.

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

- `android-build.yml`: `publish` needs `android-build`.
- `doxygen.yml`: `doxygen-deploy` needs `doxygen-generate`.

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

## Path filters

Most CI workflows start on each push and pull request, but most builds and tests do not run.
Workflow-level `paths` filters would leave required checks pending when skipped.
So most CI workflows start with a small `changes` job on Ubuntu instead.

The CodeQL workflow is an exception: it runs on pushes to `main`, pull requests to `main`, a weekly schedule,
and manual start. It does not use the `changes` job.
The Doxygen workflow also uses workflow-level triggers: pushes to `main`, pull requests that change
`Docs/**` or its workflow file, and manual start. Its `doxygen-generate` check is not required.

1. The `changes` job runs `scripts/changed_areas.py`.
2. The script compares the changed files of the commit or pull request with a path list per area.
   It prints `area=true` or `area=false` for each area.
3. Each build or test job has `needs: changes` and `if: needs.changes.outputs.<area> == 'true'`.
   When the area did not change, the job is skipped. A skipped job counts as success, so required checks still pass.
4. On manual runs (`workflow_dispatch`), all areas are true and all jobs run.

A docs-only pull request runs the Doxygen build and the checks without path filters (whitespace, style, actionlint).
A KiCad-only change runs only the KiCad design rules and the checks without path filters.
A software change runs the build and test jobs that use the changed files.

| Area | Workflow | Trigger paths |
| -- | -- | -- |
| `unit_tests` | `unit-tests.yml` | `main/**`, `UnitTests/**`, `Simulator/UnitTests/**`, `CMakeLists.txt`, the workflow |
| `visual_studio_build` | `visual-studio-build.yml` | `main/**`, `Simulator/**` without `Simulator/Android/**`, the workflow |
| `project_sync` | `visual-studio-project-sync.yml` | `main/**`, `Simulator/**` without `Simulator/Android/**`, `scripts/check_vcxproj_sync.py`, the workflow |
| `diagnostics_monitor` | `diagnostics-monitor-build.yml` | `main/**`, `Simulator/**` without `Simulator/Android/**`, the workflow |
| `esp32` | `esp32-build.yml` | `main/**`, `CMakeLists.txt`, `sdkconfig*`, the workflow |
| `android` | `android-build.yml` | `main/**`, `Simulator/Android/**`, the workflow |
| `kicad` | `kicad-design-rules.yml` | `Hardware/Kicad/**`, `.github/docker/kicad/**`, the workflow |

The `whitespace-check.yml`, `style-check.yml` and `actionlint.yml` workflows have no filter.
They are fast.
The `doxygen.yml` and `kicad-image.yml` workflows use `paths` filters on purpose.
Neither has a required check: Doxygen runs only for docs changes and `main`, and the KiCad image publishes an image.

## Main branch protection

The `main` branch has a GitHub ruleset named `Protect main`.
It blocks direct pushes, force pushes and branch deletion.
All changes to `main` must go through a pull request.
No approval is required, so you can merge your own pull request when all checks pass.

These status checks are required before a merge to `main`:

- `unit-tests`
- `host-sanitizers`
- `simulator-windows`
- `visual-studio-build`
- `project-sync`
- `diagnostics-monitor-build-debug`
- `diagnostics-monitor-build-release`
- `diagnostics-monitor-test`
- `esp32-build`
- `android-build`
- `design-rules`
- `spelling`
- `format`
- `clang-tidy`
- `actionlint`

A skipped job counts as success. So a docs-only pull request passes even when the build jobs do not run.
Do not put a required job in a matrix. When a matrix job is skipped, its checks do not appear,
so the required checks stay pending and the pull request cannot merge.
The required checks use unique job names. Jobs named `build` or `test` were renamed so each check has one name.
The `publish`, `doxygen-generate`, `doxygen-deploy`, `trailing-whitespace`, `changes`, `range` and CodeQL `analyze` checks are not required.

The ruleset has no bypass actors. A direct push to `main` fails for everyone, including administrators.
Use a pull request for each change, and let the checks finish before you merge.

To change the ruleset: open the repository on GitHub, go to Settings, Rules, Rulesets, `Protect main`.

## Are all workflows needed?

All thirteen workflows have a clear purpose. None is empty or out of date.

| # | Workflow | Verdict | Remark |
| -: | -- | -- | -- |
| 1 | Unit tests | Needed | Main correctness check. Includes the simulator tests with sanitizers. |
| 2 | Visual Studio build | Needed | Checks that the Windows simulator target still compiles. It does not test. |
| 3 | Visual Studio project sync | Needed | Cheap. Keeps `.vcxproj` lists correct. |
| 4 | Whitespace check | Useful | Cheap style check on changed files only. |
| 5 | Diagnostics monitor build + test | Needed | Tests the serial diagnostics monitor tool. |
| 6 | ESP32-S3 build | Needed | Main firmware compile check. Prints the size report and uploads the merged firmware image. |
| 7 | KiCad design rules | Needed | Correctly limited to hardware changes. Uses the KiCad 10 container image, with a local build as fallback. |
| 8 | Android build | Needed | Builds the APK and publishes a release on a manual run from `main`. |
| 9 | Doxygen documentation | Needed | Builds the docs site for `Docs/**` changes and on `main`; deploys from `main`. |
| 10 | KiCad container image | Needed | Builds the KiCad 10 image once per KiCad version. |
| 11 | CodeQL | Needed | Free security scan of the C/C++ code on pull requests, `main` pushes and each week. |
| 12 | Style checks | Needed | Makes `cspell.json`, `.clang-format` and `.clang-tidy` active for changed lines. |
| 13 | Actionlint | Needed | Cheap check of the workflow YAML and shell scripts. |

Points to consider:

1. **Simulator tests build once.**
   The separate `simulator-tests.yml` workflow was removed.
   It built the simulator tests again in Release, next to the Debug sanitizer build in `unit-tests.yml`.
   Now the simulator tests run only in job `host-sanitizers` (Debug, ASan + UBSan).
   The host unit tests still run in Release in job `unit-tests`.
   Do not add a second simulator test build without a clear reason.
2. **`visual-studio-build` and `unit-tests` job `simulator-windows`.**
   They build different targets (simulator app vs. test program) on Windows.
   Both are useful. The Windows builds are the slowest workflows.
3. **`doxygen` runs only for docs changes and `main`.**
   Pull requests run it only when they change `Docs/**` or the workflow file.
   Pushes to `main` always build the docs and deploy Pages.
4. **Style checks apply to changed lines only.**
   The repository has many old clang-format and clang-tidy findings and many words that are
   not in `cspell.json`. A full scan would fail today.
   The jobs in `style-check.yml` check only the lines changed by the push or pull request.
   This keeps the rules active for new work without a large cleanup.
5. **No workflow is clearly unneeded.**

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

### 4. Path filters

Done. All CI workflows use the shared `changes` job and `scripts/changed_areas.py`.
A skipped job counts as success, so required checks stay green.
See the Path filters section for the list of areas.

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

## Dependabot

Dependabot runs from `.github/dependabot.yml`. It is not a workflow file.
It checks for new versions each week and opens pull requests with the updates.
These pull requests go through the same ruleset and required checks as other pull requests.

| Ecosystem | Folder | What it updates |
| -- | -- | -- |
| `github-actions` | `/` | `uses:` versions in `.github/workflows` (pinned by commit SHA) |
| `gradle` | `/Simulator/Android` | Gradle plugins and Android dependencies |
| `nuget` | `/Simulator/UnitTests` | NuGet packages in `packages.config` |

Each ecosystem puts its updates in one group. So Dependabot opens about one pull request per
ecosystem per week, not one pull request per package. Merged updates stop the old alerts.

When Dependabot updates the actions group, it updates the commit SHA and the version comment together.
A Gradle update can need a build file change. Example: the AGP 9.5 update uses built-in Kotlin and
needs build tools 36.0.0. Check the `android-build` job when you merge a Gradle update.
Change the Android SDK cache key in `android-build.yml` when a package version changes.

## Rerun all workflows

To check that every workflow still works, run each workflow manually on `main`:

1. Open the repository on GitHub and select the **Actions** tab.
2. Select a workflow in the left list.
3. Select **Run workflow**, select the `main` branch, and select **Run workflow**.

All 13 workflows have `workflow_dispatch`, so all can run manually.
On a manual run, `scripts/changed_areas.py` sets all areas to true.
So all jobs run, not only the jobs of the changed area.

A manual run of `android-build.yml` from `main` also runs the `publish` job.
That job creates or updates the release `v1.0.<run number>` with the debug APK.
A manual run of `doxygen.yml` from `main` also deploys GitHub Pages.

Last full check: 2027-01-02 on `main` commit `2ff7bcc1`.
All 13 workflows ran with `workflow_dispatch` and passed.

## Recommendations

1. Path filters: done with the shared `changes` job and `scripts/changed_areas.py` (see Path filters).
   Keep all remaining workflows.
2. Simulator tests: done. They run in `unit-tests.yml` job `host-sanitizers`; the duplicate Release build in `simulator-tests.yml` is removed.
3. Main branch protection: done. Ruleset `Protect main` requires a pull request and the checks listed in Main branch protection.
4. KiCad container image: done. `kicad-image.yml` builds it and `kicad-design-rules.yml` uses it.
5. Gradle and Android SDK cache: done. `android-build.yml` uses `actions/cache` for `~/.gradle/caches`, `~/.gradle/wrapper` and the installed Android SDK packages.
6. NuGet cache: done. `unit-tests.yml` job `simulator-windows` uses `actions/cache` for `Simulator/packages`.
7. ESP-IDF cache: done. `esp32-build.yml` caches ccache. Keep the ESP-IDF container image as it is.
8. Do not chain workflows. Parallel runs are faster. Order only steps in a job, and jobs with `needs:`.
9. Job timeouts: done. Every job has `timeout-minutes` (10 to 60 minutes).
10. CodeQL and Dependabot: done. `codeql.yml` scans the C/C++ code and `.github/dependabot.yml` updates GitHub Actions, Gradle and NuGet versions.
11. Style checks: done. `style-check.yml` runs cspell, clang-format and clang-tidy on changed lines with the existing configs.
12. Action pinning: done. All `uses:` lines use a full commit SHA with a version comment; Dependabot keeps them current.
13. Android releases: done. `publish` runs only on a manual `workflow_dispatch` run from `main`, not on every push to `main`.
14. Actionlint: done. `actionlint.yml` checks all workflow files with actionlint and shellcheck.
15. Doxygen trigger: done. `doxygen.yml` runs on `main` pushes and on pull requests that change `Docs/**` or its workflow file; the old `docs` area is removed from `scripts/changed_areas.py`.
16. Action and Gradle updates: done on 2027-01-02. The action group update (for example `actions/checkout` v7.0.1) and the Android Gradle update (AGP 9.5.3, Gradle 9.9.4, built-in Kotlin, build tools 36.0.0) are merged. All 13 workflows passed on `main`.

## See also

- [TOOLS (CODE ANALYZERS & METRICS)](Tools.md)
- [SHORT TERM](TodoList.md)
- [Project Sizes](ProjectHistory.md)
