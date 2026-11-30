#Requires -Version 7.0
<#
.SYNOPSIS
Runs the legacy x86 corpus against a build of msvbvm60.dll (TC-0046).
.DESCRIPTION
Each folder of tests/legacy holds a program compiled to native code by
Visual Basic 6 (VB6.EXE /make) and expected.txt, the output.txt the program
writes when it runs with the original MSVBVM60.DLL. The program is copied
into its own work folder with the msvbvm60.dll under test beside it (a
program loads the runtime from its own folder first), run, and its
output.txt compared with expected.txt line by line. scripts/
New-LegacyCorpus.ps1 compiles the programs and records the expected output.
.PARAMETER Runtime
The msvbvm60.dll to test (x86).
.PARAMETER Corpus
The folder of the corpus (tests/legacy).
.PARAMETER Work
An empty folder for the runs.
#>
[CmdletBinding()]
param(
    [Parameter(Mandatory)][string]$Runtime,
    [Parameter(Mandatory)][string]$Corpus,
    [Parameter(Mandatory)][string]$Work
)

$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest

# 08-declare reads this variable through GetEnvironmentVariableA.
$env:WFC_LEGACY_NAME = 'legacy'
$failed = 0
$programs = @(Get-ChildItem -LiteralPath $Corpus -Directory |
        Sort-Object Name)
if ($programs.Count -eq 0) {
    Write-Output "FAIL: no programs in $Corpus"
    exit 1
}
foreach ($program in $programs) {
    $exe = Get-ChildItem -LiteralPath $program.FullName -Filter '*.exe' |
        Select-Object -First 1
    $expected = Join-Path $program.FullName 'expected.txt'
    if (-not $exe -or -not (Test-Path -LiteralPath $expected)) {
        Write-Output "FAIL: $($program.Name) has no program or expected.txt"
        ++$failed
        continue
    }
    $folder = Join-Path $Work $program.Name
    if (Test-Path -LiteralPath $folder) {
        Remove-Item -LiteralPath $folder -Recurse -Force
    }
    New-Item -ItemType Directory -Path $folder | Out-Null
    Copy-Item -LiteralPath $exe.FullName, $Runtime -Destination $folder
    $process = Start-Process -FilePath (Join-Path $folder $exe.Name) `
        -WorkingDirectory $folder -PassThru
    if (-not $process.WaitForExit(60000)) {
        $process.Kill()
        Write-Output "FAIL: $($program.Name) did not end within 60 s"
        ++$failed
        continue
    }
    $output = Join-Path $folder 'output.txt'
    $want = @(Get-Content -LiteralPath $expected)
    $got = @()
    if (Test-Path -LiteralPath $output) {
        $got = @(Get-Content -LiteralPath $output)
    }
    $difference = Compare-Object -ReferenceObject $want -DifferenceObject $got `
        -SyncWindow 0 -CaseSensitive
    if ($process.ExitCode -ne 0 -or $difference) {
        Write-Output "FAIL: $($program.Name) (exit $($process.ExitCode))"
        $difference | ForEach-Object {
            $side = $_.SideIndicator -eq '<=' ? 'expected' : 'got     '
            Write-Output "  $side $($_.InputObject)"
        }
        ++$failed
        continue
    }
    Write-Output "ok: $($program.Name) ($($want.Count) lines)"
}
if ($failed -ne 0) {
    Write-Output "$failed of $($programs.Count) programs differ"
    exit 1
}
Write-Output "all $($programs.Count) programs agree with MSVBVM60"
exit 0
