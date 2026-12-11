[CmdletBinding()]
param([switch]$Approved)
$ErrorActionPreference='Stop'
if(!$Approved){throw 'Explicit approval required'}
$root=git -C $PSScriptRoot rev-parse --show-toplevel
if($LASTEXITCODE -ne 0){throw 'Repository not found'}
function Run([string]$Exe,[string[]]$Arguments){ & $Exe @Arguments; if($LASTEXITCODE -ne 0){throw "$Exe failed: $LASTEXITCODE"} }
Push-Location $root
try {
 Run cmake @('-S','.','-B','build')
 Run cmake @('--build','build','--config','Release')
 Run ctest @('--test-dir','build','-C','Release','--output-on-failure')
 Run dotnet @('publish','engine/PowerFxHost.csproj','-c','Release','-r','win-x64','--self-contained','true','-o','build/Release/engine')
} finally {Pop-Location}
