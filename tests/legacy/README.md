# Legacy x86 corpus (TC-0046)

Programs compiled to native code by Visual Basic 6 (`VB6.EXE /make`), with
the output the original `MSVBVM60.DLL` gives them. `TC-0046-legacy` runs each
program with the library's `msvbvm60.dll` beside it and compares its
`output.txt` with `expected.txt` (`tests/Test-LegacyCorpus.ps1`); x86 builds
only.

| Folder | Binary | Expected lines | What it uses |
| --- | --- | ---: | --- |
| `01-strings` | `Strings.exe` | 15 | String functions and statements |
| `02-numbers` | `Numbers.exe` | 14 | Arithmetic, conversions, math |
| `03-arrays` | `Arrays.exe` | 10 | Arrays, Variants, records, `Erase` |
| `04-errors` | `Errors.exe` | 12 | `On Error`, `Resume`, `Err`, `Erl`, `GoSub`, `Static`, loops |
| `05-files` | `Files.exe` | 13 | Sequential, binary and random files, `Name`, `Dir`, `Kill` |
| `06-dates` | `Dates.exe` | 11 | Date arithmetic, formatting, and comparisons |
| `07-collection` | `Collect.exe` | 6 | `New Collection`, keys, `For Each`, late binding |
| `08-declare` | `Declares.exe` | 6 | `Declare`d procedures, records by reference, missing entries |

`dumpbin /headers /dependents` identifies each tracked executable as a
PE for x86 with a direct import of `MSVBVM60.DLL`. The Windows x86 CI job
runs the binaries. The x64 commit gate can inspect the files and runs
the separate object and error helper tests.

The programs start with Sub Main, write `output.txt` in the current folder and
use no forms, classes of their own, or `App`/`Screen` (the object engine is not
reproduced, see `COMPATIBILITY.md`). Formats are fixed so the output does not
depend on the regional settings.

To change a program, edit its `Program.bas` and run
`pwsh scripts/New-LegacyCorpus.ps1 -Name <folder>` on a machine with Visual
Basic 6 and the original runtime: it compiles the program into its folder and
records `expected.txt`. The files here are kept byte for byte
(`.gitattributes`).
