param([Parameter(Mandatory)][ValidatePattern('^P[0-9]{3}$')][string]$Id,[Parameter(Mandatory)][ValidateSet('Check','Apply','Reverse')][string]$Mode,[Parameter(Mandatory)][ValidateSet('Success','Failure')][string]$Outcome,[switch]$Approved)
$ErrorActionPreference='Stop'
if(!$Approved){throw 'Approval required'}
$path=git -C $PSScriptRoot rev-parse --path-format=absolute --git-path patch-history.jsonl
if($LASTEXITCODE -ne 0){throw 'No repository'}
[pscustomobject]@{utc=[DateTime]::UtcNow.ToString('o');id=$Id;mode=$Mode;outcome=$Outcome} | ConvertTo-Json -Compress | Add-Content -LiteralPath $path -Encoding UTF8
