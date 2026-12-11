[CmdletBinding(SupportsShouldProcess)]
param([Parameter(Mandatory)][ValidatePattern('^P[0-9]{3}$')][string]$Id,[ValidateSet('Check','Apply','Reverse')][string]$Mode='Check',[switch]$Approved)
$ErrorActionPreference='Stop'
$root=(git -C $PSScriptRoot rev-parse --show-toplevel)
if($LASTEXITCODE -ne 0){throw 'Repository not found'}
$manifest=Get-Content -Raw -LiteralPath (Join-Path $root 'patches/manifest.json') | ConvertFrom-Json
$entry=@($manifest | Where-Object id -eq $Id)
if($entry.Count -ne 1){throw "Unknown or duplicate patch $Id"}
$diff=Join-Path $root "patches/pending/$Id.diff"
if(!(Test-Path -LiteralPath $diff)){throw "Missing patch $Id"}
Push-Location $root
try {
 $argsList=@('apply','--index','--whitespace=error')
 if($Mode -eq 'Reverse'){$argsList+='--reverse'}
 & git @argsList --check $diff
 if($LASTEXITCODE -ne 0){throw "Patch conflict: $Id"}
 if($Mode -eq 'Check'){return}
 if(!$Approved){throw 'Explicit approval required'}
 if((git branch --show-current) -notlike 'audit/*'){throw 'Use an audit branch'}
 if($PSCmdlet.ShouldProcess($Id,$Mode)){
  & git @argsList $diff
  if($LASTEXITCODE -ne 0){throw "Patch failed: $Id"}
 }
} finally {Pop-Location}
