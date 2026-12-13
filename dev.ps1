#Requires -Version 7.0
# Resolve tools from the caller's environment and restore the working directory on failure.
[CmdletBinding(PositionalBinding = $true)]
param(
    [ValidateSet('kit', 'check', 'verify', 'replay', 'trace', 'policy')]
    [string]$Command = 'verify',
    [string]$Match
)
$ErrorActionPreference = 'Stop'
$python = (Get-Command python -CommandType Application -ErrorAction Stop | Select-Object -First 1).Source
function Invoke-SoccerPython {
    & $python -X utf8 -B @args
    if ($LASTEXITCODE -ne 0) { throw "Python exited with status $LASTEXITCODE." }
}

Push-Location -LiteralPath $PSScriptRoot
try {
    switch ($Command) {
        'check'  { Invoke-SoccerPython build.py --check }
        'kit'    { Invoke-SoccerPython kit/build.py --init }
        'replay' { Invoke-SoccerPython tools/replay.py }
        'policy' { Invoke-SoccerPython tools/replay.py --policy }
        'trace'  {
            if (-not $Match) { throw 'Use ./dev.ps1 trace <match_id>' }
            Invoke-SoccerPython tools/replay.py --trace $Match
        }
        'verify' {
            Invoke-SoccerPython build.py --check
            $suffix = if ($IsWindows) { '.exe' } else { '' }
            if (-not (Test-Path -LiteralPath "kit/build/arena_soccer$suffix") -or
                -not (Test-Path -LiteralPath "kit/build/baseline$suffix")) {
                Invoke-SoccerPython kit/build.py --init
            }
            Invoke-SoccerPython kit/play.py player.cpp --preflight
        }
    }
} finally {
    Pop-Location
}
