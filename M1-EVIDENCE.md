# wfc-vbrun: M1 evidence inventory

**Status:** M1 baseline recorded, 2026-12-04.

## Reference identity and ABI

The installed x86 `MSVBVM60.DLL` reports file and product version
6.00.9848. Its SHA-256 matches WFC's
`evidence/reference/msvbvm60-6.0-runtime.json` capture:
`898288BD3B21D0E7D5F406DF2E0B69A5BBFA4F241BAF29A2CDF8A3CF4D4619F2`.
The target label is 6.0.98.

All 635 name/ordinal pairs in `src/wfcvbrun.def` match the capture.
The base is 100 and the last ordinal is 2010. The 1,911 slots include
1,276 holes. This was checked from the source definition against the
captured PE inventory. TC-0001 checks the built DLL, using the JSON capture
in WFC and the recorded requirement tables in the standalone library.

The reference is x86. The ABI uses stdcall for many helpers, ECX/EDX
register arguments for some compiler helpers, x87 stack operands for
numeric helpers, and compiled frame conventions for control flow.
`IID_IVbaHost` is a data export. The
[implementation record](requirements/implementation-status.md) identifies
the relevant families and test cases.

Windows x86, x64 and ARM64 have CI builds. The eight programs in
[TC-0046](tests/legacy/README.md) are native VB6 x86 binaries. The x64 and
ARM64 builds exercise the translated or portable helper interfaces.
Winelib and other platform limitations are listed in the
[roadmap](ROADMAP.md).

## Compatibility matrix

Verified means the listed evidence covers the stated boundary. Partial
means evidence exists for some behavior within the family.

| Family | Exports | Requirement | Evidence and disposition |
| --- | ---: | --- | --- |
| Export directory | 635 | REQ-0001, REQ-0007 | Verified name and ordinal map. TC-0001 checks the built PE. TC-0045 checks library registration. |
| Engine and hosting | 58 | REQ-0002 | Partial. TC-0019 exercises engine entries. TC-0046 covers native VB6 programs starting with Sub Main. Compiled classes, forms and p-code remain deferred. |
| Compiler helpers | 334 | REQ-0003 | Partial. TC-0012 covers register calls and TC-0017 frame helpers. TC-0023 to TC-0043 include reference call cases for conversions, arrays and operators. Boundary and error cases remain open. |
| Language runtime | 198 | REQ-0004 | Partial. The reference call cases and TC-0046 cover representative strings, dates, files, numbers and collections. More conversion and locale cases remain open. |
| Members and memory | 24 | REQ-0005 | Partial. TC-0002, TC-0015 and TC-0016 cover helpers, members and records. Compiled object engine behavior remains deferred. |
| Native numeric support | 21 | REQ-0006 | Partial. TC-0013 and TC-0014 cover x87 conversion and math. The x86 ABI is distinct from the portable helper interface. |

Unknowns include untested argument and error combinations, platform behavior
outside the CI matrix, and foreign hosts beyond the compiled-program corpus.
Existing limits and the approved object and p-code deferral are recorded in
[compatibility](COMPATIBILITY.md). M2 expands differential behavior tests,
and M3 expands the compiled-program corpus.

## Requirement inventory

This list identifies existing records, not a claim of reference parity.
Test IDs are those named in each record; consult its verification section
for scope and the test index for actual execution paths.

| Requirement | Subject | Test IDs named in record |
| --- | --- | --- |
| [REQ-0001](requirements/req-0001-runtime-binary-loader-contract.md) | VB6 runtime binary identity and loader contract | TC-0001, TC-0045 |
| [REQ-0002](requirements/req-0002-engine-hosting-exports.md) | VB6 execution-engine and hosting exports | TC-0001, TC-0012, TC-0015, TC-0019, TC-0045 |
| [REQ-0003](requirements/req-0003-compiler-helper-exports.md) | VB6 compiler-helper export ABI | TC-0004, TC-0005, TC-0006, TC-0007, TC-0008, TC-0009, TC-0010, TC-0012, TC-0013, TC-0015, TC-0016, TC-0017, TC-0018, TC-0019, TC-0021, TC-0022, TC-0023, TC-0024, TC-0025, TC-0026, TC-0027, TC-0028, TC-0029, TC-0030, TC-0031, TC-0032, TC-0033, TC-0034, TC-0035, TC-0036, TC-0037, TC-0038, TC-0039, TC-0040, TC-0041, TC-0042, TC-0043, TC-0044 |
| [REQ-0004](requirements/req-0004-language-runtime-exports.md) | VB6 language-runtime service exports | TC-0002, TC-0003, TC-0004, TC-0005, TC-0006, TC-0007, TC-0009, TC-0010, TC-0011, TC-0020, TC-0022, TC-0023, TC-0024, TC-0025, TC-0026, TC-0027, TC-0028, TC-0029, TC-0030, TC-0031, TC-0032, TC-0033, TC-0034, TC-0035, TC-0036, TC-0037, TC-0038, TC-0039, TC-0040, TC-0041, TC-0042, TC-0043 |
| [REQ-0005](requirements/req-0005-member-memory-exports.md) | VB6 member and memory helper exports | TC-0002, TC-0015, TC-0016 |
| [REQ-0006](requirements/req-0006-numeric-support-exports.md) | VB6 native numeric support exports | TC-0013, TC-0014 |
| [REQ-0007](requirements/req-0007-export-directory-layout.md) | VB6 runtime export-directory layout | TC-0001 |
