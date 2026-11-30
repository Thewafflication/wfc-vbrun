#Requires -Version 7.0
<#
.SYNOPSIS
Compiles the legacy x86 corpus with Visual Basic 6 and records the output of
the original runtime (TC-0046).
.DESCRIPTION
For every folder of tests/legacy (one project: a .vbp and its modules), the
project is compiled to native code with VB6.EXE /make into the folder, then
the program runs in a temporary folder with the installed MSVBVM60.DLL and
the output.txt it writes becomes expected.txt. Needs Visual Basic 6 and the
original runtime; no elevation. The programs start with Sub Main, write
output.txt in the current folder and use no forms, classes of their own or
App/Screen (the object engine is not reproduced; see COMPATIBILITY.md).
.PARAMETER Corpus
The corpus folder (tests/legacy by default).
.PARAMETER Name
Only the folders matching this wildcard.
.PARAMETER Vb6
The Visual Basic 6 compiler.
#>
[CmdletBinding()]
param(
    [string]$Corpus = (Join-Path (Split-Path -Parent $PSScriptRoot) `
            'tests/legacy'),
    [string]$Name = '*',
    [string]$Vb6 = 'C:\Program Files (x86)\Microsoft Visual Studio\VB98\VB6.EXE'
)

$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest

$env:WFC_LEGACY_NAME = 'legacy'
$folders = Get-ChildItem -LiteralPath $Corpus -Directory -Filter $Name
foreach ($program in $folders) {
    $project = Get-ChildItem -LiteralPath $program.FullName -Filter '*.vbp' |
        Select-Object -First 1
    if (-not $project) {
        continue
    }
    $log = Join-Path ([IO.Path]::GetTempPath()) "legacy-$($program.Name).log"
    $make = Start-Process -FilePath $Vb6 -PassThru -ArgumentList @(
        '/make', $project.FullName, '/outdir', $program.FullName, '/out', $log)
    if (-not $make.WaitForExit(300000)) {
        $make.Kill()
        throw "VB6 did not finish $($project.Name)"
    }
    $text = Get-Content -LiteralPath $log -Raw
    if ($text -notmatch 'succeeded') {
        throw "VB6 could not build $($project.Name): $text"
    }
    $exe = Get-ChildItem -LiteralPath $program.FullName -Filter '*.exe' |
        Select-Object -First 1
    $run = Join-Path ([IO.Path]::GetTempPath()) "legacy-$($program.Name)"
    if (Test-Path -LiteralPath $run) {
        Remove-Item -LiteralPath $run -Recurse -Force
    }
    New-Item -ItemType Directory -Path $run | Out-Null
    Copy-Item -LiteralPath $exe.FullName -Destination $run
    $process = Start-Process -FilePath (Join-Path $run $exe.Name) `
        -WorkingDirectory $run -PassThru
    if (-not $process.WaitForExit(60000)) {
        $process.Kill()
        throw "$($exe.Name) did not end with the original runtime"
    }
    Copy-Item -LiteralPath (Join-Path $run 'output.txt') `
        -Destination (Join-Path $program.FullName 'expected.txt')
    Remove-Item -LiteralPath $run -Recurse -Force
    Write-Output "$($program.Name): $($exe.Name), expected.txt recorded"
}
