# Legacy x86 corpus (TC-0046)

Programs compiled to native code by Visual Basic 6 (`VB6.EXE /make`), with
the output the original `MSVBVM60.DLL` gives them. `TC-0046-legacy` runs each
program with the library's `msvbvm60.dll` beside it and compares its
`output.txt` with `expected.txt` (`tests/Test-LegacyCorpus.ps1`); x86 builds
only.

| Folder | What it uses |
| --- | --- |
| `01-strings` | The string functions and statements |
| `02-numbers` | Integer, floating-point and Currency arithmetic, conversions, math |
| `03-arrays` | Fixed and dynamic arrays, Variants, records, `Erase` |
| `04-errors` | `On Error`, `Resume`, `Err`, `Erl`, `GoSub`, `Static`, loops |
| `05-files` | Sequential, binary and random files, `Name`, `Dir`, `Kill` |
| `06-dates` | Dates built, added, compared and formatted |
| `07-collection` | `New Collection`, keys, `For Each`, late binding |
| `08-declare` | `Declare`d procedures, records by reference, missing entries |

The programs start with Sub Main, write `output.txt` in the current folder and
use no forms, classes of their own, or `App`/`Screen` (the object engine is not
reproduced, see `COMPATIBILITY.md`). Formats are fixed so the output does not
depend on the regional settings.

To change a program, edit its `Program.bas` and run
`pwsh scripts/New-LegacyCorpus.ps1 -Name <folder>` on a machine with Visual
Basic 6 and the original runtime: it compiles the program into its folder and
records `expected.txt`. The files here are kept byte for byte
(`.gitattributes`).
