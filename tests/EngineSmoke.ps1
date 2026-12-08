$ErrorActionPreference = 'Stop'
$exe = Join-Path $PSScriptRoot '../build/Release/engine/PowerFxHost.exe'
$cases = @(
    @{ formula='1+2'; expected='3' },
    @{ formula='Set(varScore, 10); Set(varScore, varScore+5); varScore'; expected='15' },
    @{ formula='varScore'; expected='15' },
    @{ formula='UpdateContext({locScore:25}); locScore'; expected='25' },
    @{ formula='ClearCollect(colItems,{ID:1}); CountRows(colItems)'; expected='1' },
    @{ formula='Collect(colItems,{ID:2}); CountRows(colItems)'; expected='2' },
    @{ formula='RemoveIf(colItems,ID=1); CountRows(colItems)'; expected='1' },
    @{ formula='CountRows(Products)'; expected='3' },
    @{ formula='Patch(Products,LookUp(Products,ID=1),{Price:950}); LookUp(Products,ID=1,Price)'; expected='950' },
    @{ formula='Remove(Products,LookUp(Products,ID=2)); CountRows(Products)'; expected='2' },
    @{ formula='Patch(Products,Defaults(Products),{ID:4,Name:"Monitor",Price:200}); CountRows(Products)'; expected='3' },
    @{ formula='RemoveIf(Products,true); CountRows(Products)'; expected='0' },
    @{ formula='RESET_SESSION'; expected='Sessie gewist' },
    @{ formula='CountRows(Products)'; expected='3' }
)
$p = [System.Diagnostics.Process]::new()
$p.StartInfo.FileName = (Resolve-Path $exe).Path
$p.StartInfo.UseShellExecute = $false
$p.StartInfo.RedirectStandardInput = $true
$p.StartInfo.RedirectStandardOutput = $true
$p.StartInfo.CreateNoWindow = $true
[void]$p.Start()
try {
    foreach ($case in $cases) {
        $p.StandardInput.WriteLine([Convert]::ToBase64String([Text.Encoding]::UTF8.GetBytes($case.formula)))
        $p.StandardInput.Flush()
        $read = $p.StandardOutput.ReadLineAsync()
        if (!$read.Wait(15000)) { throw "Engine timeout: $($case.formula)" }
        $line = $read.Result
        if (!$line -or !$line.StartsWith('OK ')) { throw "Engine error: $($case.formula): $line" }
        $actual = [Text.Encoding]::UTF8.GetString([Convert]::FromBase64String($line.Substring(3)))
        if ($actual -cne $case.expected) { throw "Expected $($case.expected), got $actual for $($case.formula)" }
        Write-Host "PASS: $($case.formula)"
    }
} finally {
    $p.StandardInput.Close()
    if (!$p.WaitForExit(2000)) { $p.Kill() }
    $p.Dispose()
}
