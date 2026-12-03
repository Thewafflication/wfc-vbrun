# wfc-vbrun: M1 evidence inventory

**Status:** In progress; source and documentation review, 2026-12-03.

## Scope and evidence

The reference is an x86 MSVBVM60.DLL 6.00.9848, as recorded in the
[implementation status](requirements/implementation-status.md); the target
label is 6.0.98. The implementation record inventories export families and
requirements and reports 635 exports called by at least one test. It records
both stdcall and register-call families, so a single calling convention must
not be assumed. Reference cases do not prove all inputs; compiled object and
p-code engines remain deferred under the WFC 1.0 profile.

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

## Remaining M1 work

Complete the member-level and behavior-level matrix, identify reference
fixtures and environment details, and resolve scope decisions in the
[completion plan](COMPLETION-PLAN.md). A test ID in this inventory identifies
an existing test; it does not imply that all associated behavior is verified.
