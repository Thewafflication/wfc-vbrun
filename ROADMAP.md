# wfc-vbrun roadmap

VBRUN 0.8.1 targets `MSVBVM60.DLL` 6.0.98. The installed reference behind
the evidence is x86 file version 6.00.9848. See the
[completion plan](COMPLETION-PLAN.md) for milestones and the
[M1 inventory](M1-EVIDENCE.md) for the export and ABI baseline.

The DLL serves VB6 runtime entry points. Registration records the library
identity under `Software\WFC\Libraries\vbrun`. The OCX class factory,
control ProgID and Microsoft type library milestones apply to WFC's
control libraries. Compiled project object creation and p-code remain
deferred under REQ-0002.

The 0.8.1 runtime conformance work expands the conversion and string
fixtures and checks conversion errors, Variant ownership and compiled
frames. The next milestone extends the native x86 VB6 corpus.
See the [compatibility record](COMPATIBILITY.md) for current limits.

## Platform track

- [x] Windows x86, x64, ARM64 (MSVC) passing in CI.
- [ ] Linux x86, x64 and ARM through Winelib (`cmake/winelib.cmake`): x64 and x86
      build and pass in CI; arm64 builds, but Wine 9 hangs when it runs the
      tests, so they are not run there yet.
- [ ] WebAssembly with Emscripten: not possible for this library (it is made of Windows API calls); the static helpers move to a portable core first.
- [ ] A browser demo of the example program.

## Toolchain track

- [ ] Build with WFC's own C++ compiler and C++ library. Blocked: neither
      exists yet. Until then the library builds with MSVC, and with GCC or
      Clang through Winelib and Emscripten.

## WSP track

- [x] WSP 1.4.0 as a submodule (`wsp/`), adoption record in
      [docs/WSP-ADOPTION.md](docs/WSP-ADOPTION.md).
- [x] WSP hardening flags (WSP-SEC-0015) in the standalone build.
- [ ] 80-column source style (WSP-STYLE-0001) for the library sources; the
      generated tables are exempt. CI reports the findings meanwhile.
- [x] The requirements are here (`requirements/`); WFC runs the corpus cases.
- [ ] A traceability check (`wsp/tools/Test-Traceability.ps1`) in CI.
- [ ] Windows code signing and the version resource review.
