# wfc-vbrun


## Current compatibility status

Version 0.8.3. The repository reports all 635 named exports implemented and
each called by a test. Reference call cases exist, but export coverage does
not establish behavior parity. The older roadmap version label is historical.
The p-code and object engines remain outside the WFC 1.0
profile.

`InStrB` searches the full byte length of Variant strings, including a
final odd byte. COM object Variant references are validated before querying
the interface. The native fixture inventory records the compiled programs
used to verify the supported runtime paths.

See the [completion plan](COMPLETION-PLAN.md) for milestones, increments,
evidence and exit criteria; the [M1 evidence inventory](M1-EVIDENCE.md)
records current requirements, tests and open baseline questions. The plan is
proposed; unchecked work and reference behavior are not yet verified.

The VBRUN compatibility library of WFC: an `MSVBVM60.DLL`-compatible export
directory (`msvbvm60.dll`, ordinal base 100, 635 named exports in 1,911 slots)
with real implementations for the helpers WFC has confirmed against the
installed reference runtime: all 635 have an implementation. The p-code
entries (`ProcCallEngine`, `MethCallEngine`) stop the program with a
diagnostic, since WFC has no p-code engine.

- `src/` library sources; `implemented.txt` lists the exports that have an
  implementation, `wfcvbrun.def` and `vbrun_exports.inc` are generated from it.
- `tests/` the export-directory test (also in standalone Windows builds),
  the helper tests and the reference call cases (`tests/cases/<family>.cases` with the reference results in
  `.expected`).
- `scripts/` `New-VbrunExports.ps1` regenerates the export files,
  `Probe-Vbrun.ps1` and `Probe-VbrunCases.ps1` probe a 32-bit reference runtime.
- `VERSION` the library version, stamped into the DLL's version resource.

Targets: `wfc_vbrun` (DLL, `msvbvm60.dll`) and `wfc_vbrun_static` (static
library `wfcvbrun_static.lib`), so a program can link the helpers either way.

## Screenshots

The runtime has no window of its own, so there is nothing to photograph. The
picture is the test session: every test case, `TC-NNNN-<short-name>`, with its
result and time, as ctest printed them on Windows x64.

![wfc-vbrun test results on Windows x64: 44 of 44 test cases pass](docs/images/windows-x64.png)

`scripts/New-SessionImage.ps1` regenerates it from the real ctest run
(`scripts/render_card.py` draws the card in the WFC house style).

### Linux (Winelib)

![wfc-vbrun built and tested on Linux x64 with Winelib](docs/images/linux-winelib-x64.png)

The CI session on Linux x64: the library is built with Wine's `wineg++` and its
test runs. The same session for [x86](docs/images/linux-winelib-x86.png) and
[arm64](docs/images/linux-winelib-arm64.png) (arm64 builds only; Wine hangs
there). These images are rendered from the real CI output by
`scripts/render_terminal.py`.

## Roadmap, compatibility and platforms

- [ROADMAP.md](ROADMAP.md): milestones from 0.6.x to Microsoft parity,
  including the platform and toolchain tracks.
- [COMPATIBILITY.md](COMPATIBILITY.md): how far the library matches the
  Microsoft component.
- [docs/WSP-ADOPTION.md](docs/WSP-ADOPTION.md): the WSP baseline the library
  follows (`wsp/` submodule).

| Platform | Status |
| --- | --- |
| Windows x86, x64, ARM64 (MSVC) | built and tested in CI |
| Linux x86, x64, ARM through Winelib | x64 and x86 build and test in CI; arm64 builds only (Wine hangs there); `cmake/winelib.cmake` |
| WebAssembly (Emscripten) | experimental CI job; not possible for this library yet |
| WFC's own C++ compiler and library | planned; neither exists yet |

## Building on its own

```
git clone --recurse-submodules https://github.com/Thewafflication/wfc-vbrun
cmake -S wfc-vbrun -B out/build
cmake --build out/build --config Debug
ctest --test-dir out/build -C Debug
```

Under Winelib: `-DCMAKE_TOOLCHAIN_FILE=cmake/winelib.cmake
-DWFC_WARNINGS_AS_ERRORS=OFF`. For WebAssembly use `emcmake cmake`.

## Version and target

The version is in `VERSION` and the Microsoft component it stands in for in
`TARGET`: **vbrun** targets MSVBVM60.DLL 6.0.98 (Visual Basic 6.0 SP6). The version stays
`0.<target major>.<target minor>` until the library matches the Microsoft one
functionally; then it takes the Microsoft version. Both are stamped into the
DLL's version resource (`FileVersion`, `Comments`).

## Registration with Windows

`regsvr32 msvbvm60.dll` (`/u` to remove) writes `Software\WFC\Libraries\vbrun`
(version, target, path). `WFC_REGISTER_SCOPE=user|machine` picks the registry
(default: the machine, the user when that is not writable). The runtime does not create objects through COM yet.

Each library is also a WPM package of its own (`wfc-vbrun`), whose install script
copies the DLL to `lib\wfcvbrun\<version>\<arch>` of the WFC installation and
registers it, so dynamically linked programs get an update by installing that
package alone.

Part of [WFC](https://github.com/Thewafflication/wfc), where it is mounted at
`lib/wfc-vbrun`. Licence: GPL-3.0-or-later (see the WFC `LICENSE`).
