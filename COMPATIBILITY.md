# wfc-vbrun: compatibility with MSVBVM60.DLL

Target: **MSVBVM60.DLL 6.0.98 (Visual Basic 6.0 SP6)**. Library version: **0.8.2**.

`msvbvm60.dll` exports the helper functions of the Visual Basic 6.0 runtime
(`MSVBVM60.DLL`) under their original names. The list of what the reference
runtime exports is kept in WFC's evidence (`evidence/reference`); the library
implements all 635 of them.

| Item | Count |
| --- | ---: |
| Exports implemented | 635 |
| Exports of the reference runtime | see `src/vbrun_exports.inc` |

## Registration

| Item | Value |
| --- | --- |
| Library key | `Software\WFC\Libraries\vbrun` (version, target, path) |
| COM classes | none (the runtime registers no classes) |

## How it is checked

Every export is called by at least one test (see
`requirements/implementation-status.md`).

- `vbrun_tests` (`TC-0001-library`) compares the built export directory
  with the captured name and ordinal map. Standalone Windows builds use the
  reference tables in REQ-0002 through REQ-0006. WFC uses the JSON capture
  directly.
- The call cases (`TC-0023` to `TC-0043`, `TC-NNNN-cases-<family>`) call the exports with the
  arguments in `tests/cases/<family>.cases` and compare the results with
  `.expected`, which holds the installed runtime's answers.
- TC-0025 checks radix and rounding boundaries. TC-0017 checks conversion
  errors 6, 13 and 94, Variant ownership and exception delivery in an
  MSVC x86 frame. Conversion values and errors are recorded in the
  [VB6 argument probe][vb6-conversion-probe] and
  [legacy x86 corpus](tests/legacy/README.md).
- TC-0029 covers `Str` and `Str$` with Single and Currency Variants
  holding 0.1. Both return `" .1"`, matching the
  [recorded VB6 library probe][vb6-library-probe]. It also checks
  case-sensitive and case-insensitive `InStr` matches using modes 0, 1,
  3 and 1033 from the [argument probe][vb6-argument-probe] and
  [statement probe][vb6-statement-probe].
- TC-0006 covers `rtcInStr` (the Variant `InStrB` export) with odd-length
  BSTRs. An in-process VB6 probe of MSVBVM60.DLL 6.00.9848 used
  `ChrB$(65) & ChrB$(66) & ChrB$(67)` and searched for `ChrB$(67)`.
  Starting at 1 or 3 returned byte 3, starting at 4 returned 0, and
  an empty needle at start 4 also returned 0. A search through an
  embedded zero byte still returned the final byte's index.
- 22 unit test programs cover the families that need a running program, x87
  operands or registers, or compiled-code frames:
  - `TC-0002-helpers-memory`, `TC-0003-helpers-clock`, `-systemmisc`,
    `-systemmore`, `-settings`, `-errobj`, `-objects`, `-late`, `-foreach`,
    `-midstmt`;
  - the file statements: `-openfiles`, `-filedata`, `-filemisc`, `-owner`;
  - `-regcall`, `-x87`, `-x87math`, `-members`, `-records`, `-frames`,
    `-engine`.

  Their expected values come from the reference: the probe scripts, Visual
  Basic 6 programs built with `VB6.EXE /make`, or its disassembly.
- `vbrun_static_tests` (`TC-0044-static`) links the static library.
- `vbrun_dll_test` (`TC-0045-dll`, in C) loads the DLL and checks its
  version and registration.
- The legacy corpus (`TC-0046-legacy`, x86 only) runs eight programs
  compiled by Visual Basic 6 with this `msvbvm60.dll` beside them and
  compares their output with what the original runtime gives them
  (`tests/legacy`).

## Known gaps

- The object engine (instances of a compiled project's classes, forms,
  predeclared instances) and the p-code engine are not reproduced:
  `VBDllGetClassObject` and the `TipCreateInstance*` calls answer
  `CLASS_E_CLASSNOTAVAILABLE`, `ThunRTMain` runs a program that starts with
  Sub Main only, and `ProcCallEngine`/`MethCallEngine` stop the program
  with a diagnostic. The owner approved this deferral as the compatibility
  profile of `REQ-0002` (2026-11-18). It affects programs compiled to
  p-code and programs that start with a form or create the project's own
  classes.
- The `App`, `Screen` and other members of the VB global object
  (`__vbaNew2` of the VB `Global` class) belong to the object engine and are
  not available to a compiled program.
- Errors reach the `On Error` handlers of compiled code on x86 only. There,
  while a program started by `ThunRTMain` runs, an error a helper raises is
  an exception (0xC000008F with two parameters) that `__vbaExceptHandler`
  hands to the procedure's handler, with `Erl` from the procedure's line
  table; an error no procedure handles shows "Run-time error" and ends the
  program. Elsewhere (other architectures, a helper called outside a
  compiled program, as the unit tests do) the error stays the thread's
  error and the helper returns.
- `New Collection` gives the runtime's own Collection (Item, Add, Count,
  Remove, For Each, late binding); its enumerator walks the items as they
  were when the loop started.
- The error numbers of some conversions differ from Microsoft's (see the WFC
  planning notes for the distribution milestone).

[vb6-library-probe]: https://github.com/Thewafflication/wfc/blob/fb74f34/evidence/reference/library-probe/vb6-reference.txt#L1008-L1038
[vb6-argument-probe]: https://github.com/Thewafflication/wfc/blob/fb74f34/evidence/reference/argument-probe/vb6-reference.txt#L957-L961
[vb6-statement-probe]: https://github.com/Thewafflication/wfc/blob/fb74f34/evidence/reference/statement-probe/vb6-reference.txt#L676-L677
[vb6-conversion-probe]: https://github.com/Thewafflication/wfc/blob/fb74f34/evidence/reference/argument-probe/vb6-reference.txt#L1488-L1703
