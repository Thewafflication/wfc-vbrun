# wfc-vbrun: compatibility completion plan

**Status:** Proposed; baseline 2026-12-03. **Version:** 0.8.0.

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

- [ ] **M2.1** Expand differential conversion, string, variant and boundary
  cases against the reference runtime.
- [ ] **M2.2** Add error number, ownership and calling-convention fixtures,
  including failures and compiled frames.
- [ ] **M2.3** Fix discrepancies in small increments and link each fix to a
  requirement and regression case.

**Exit:** All increments have linked evidence or an explicitly approved
variance; the milestone status and remaining work are recorded.

### M3: Compiled-program compatibility

- [ ] **M3.1** Inventory legacy x86 binaries and expected outputs, and add
  representative compiled program fixtures.
- [ ] **M3.2** Exercise object lifecycle and native error paths within the
  existing supported scope.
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
