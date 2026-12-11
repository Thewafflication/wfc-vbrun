# wfc-vbrun: compatibility completion plan

**Status:** Proposed; baseline 2026-12-03. **Version:** 0.8.3.

**Reference target:** MSVBVM60.DLL 6.0.98.

## Baseline and scope

The repository reports all 635 named exports implemented and each called by a
test. Reference call cases exist, but export coverage does not establish
behavior parity. The p-code and object engines remain outside the WFC 1.0 profile.

This plan defines proposed work, not a claim that compatibility has been
measured. Scope changes and variances require the relevant owner decision.
The library version and release schedule are not changed by this plan.

## Milestones and increments

Complete increments in order within a milestone; milestones may overlap when
their dependencies and files permit. Each increment produces a reviewable
change with requirements, tests and evidence updated together.

### M1: Surface and baseline

- [x] **M1.1** Record the reference DLL identity, export names, ordinals,
  calling conventions and supported architectures.
- [x] **M1.2** Map each export family to requirements, existing cases and
  missing behavior; resolve stale version and control-factory claims.
- [x] **M1.3** Publish the matrix with explicit verified, partial, unknown and
  deferred states.

**Exit recorded 2026-12-04.** The [M1 evidence inventory](M1-EVIDENCE.md)
records the installed DLL identity, export map, ABI boundaries and evidence
by family. Behavior gaps and scope decisions continue in M2 through M5.

**Exit:** All increments have linked evidence or an explicitly approved
variance; the milestone status and remaining work are recorded.

### M2: Runtime conformance

- [x] **M2.1** [TC-0025][m2-convert] adds radix and rounding boundaries.
  [TC-0029][m2-varstrings] adds fractional `Str` and `InStr` compare modes.
  TC-0006 verifies byte-position searches in odd-length strings.
- [x] **M2.2** [TC-0017][m2-frames] checks conversion errors 6, 13 and 94,
  caller ownership on failure and success, and exception delivery to a
  compiled MSVC x86 frame. [TC-0046][m2-legacy] exercises VB6 `On Error`,
  `Resume` and `Erl` with the recorded native corpus.
- [x] **M2.3** [REQ-0004][m2-services] links the `Str` formatting,
  Variant ownership and `InStr` fixes to their regression cases.
  [REQ-0003][m2-helpers] covers the compiler conversion helpers.

The [compatibility record](COMPATIBILITY.md) links the captured VB6
results and documents the remaining limitations. The `InStr` comparison
cases cover ASCII. Locale-specific collation and conversion errors
outside the recorded cases remain open.

[m2-convert]: tests/tc-0025-cases-convert.tex
[m2-varstrings]: tests/tc-0029-cases-varstrings.tex
[m2-frames]: tests/tc-0017-frames.tex
[m2-legacy]: tests/legacy/README.md
[m2-services]: requirements/req-0004-language-runtime-exports.md
[m2-helpers]: requirements/req-0003-compiler-helper-exports.md

**Exit:** All increments have linked evidence or an explicitly approved
variance; the milestone status and remaining work are recorded.

### M3: Compiled-program compatibility

- [x] **M3.1** Identify the eight existing compiled program fixtures, verify
  their architectures and runtime import, and inventory their expected
  outputs. See the [legacy corpus](tests/legacy/README.md).
- [ ] **M3.2** Exercise object lifecycle and native error paths within the
  existing supported scope. TC-0006 now covers invalid COM object
  Variant references. The compiled Collection and error-handler
  cases run in TC-0046 on the x86 CI lane.
- [ ] **M3.3** Document App, Screen, error handler and object limitations with
  reproducible results.

**Exit:** All increments have linked evidence or an explicitly approved
variance; the milestone status and remaining work are recorded.

### M4: Deferred engines decision

- [ ] **M4.1** Retain the approved WFC 1.0 object and p-code deferral unless
  the owner changes it.
- [ ] **M4.2** If expanded, specify object/class/form lifecycle and p-code
  dispatch as separate requirements.
- [ ] **M4.3** Implement and validate any approved expansion against original
  compiled programs; otherwise record the deferral.

**Exit:** All increments have linked evidence or an explicitly approved
variance; the milestone status and remaining work are recorded.

### M5: Release readiness

- [ ] **M5.1** Close or disposition every matrix row and reconcile
  compatibility and version records.
- [ ] **M5.2** Validate standalone packaging and x64 locally, with other
  architectures in CI.
- [ ] **M5.3** Publish traceability, reproducible reference evidence and a
  release readiness record.

**Exit:** All increments have linked evidence or an explicitly approved
variance; the milestone status and remaining work are recorded.

## Verification and completion gate

- Every in-scope requirement has a status and linked test or reference
  evidence; unknowns and unsupported behavior are not counted as passing.
- Record reference component, environment, expected and actual behavior,
  and a disposition for each difference. Update compatibility documentation
  in the same increment as behavior or evidence changes.
- Run the library commit gate and x64 verification locally; use CI for x86
  and ARM64. Validate standalone and WFC integration when each is claimed.
- Record approved exclusions, platform results, package verification and
  release readiness before declaring the agreed scope complete.

## Dependencies and decisions

Reference systems, test fixtures, provider availability and any foreign
client or host support must be identified before their corresponding
increments can close. Existing approved WFC deferrals remain in force.
Library changes that require WFC integration are coordinated separately;
this plan does not authorize changes to the parent WFC repository.
