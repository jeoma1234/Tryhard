[CmdletBinding()]
param([switch]$Approved)
$ErrorActionPreference='Stop'
if(!$Approved){throw 'Approval required'}
$root=git -C $PSScriptRoot rev-parse --show-toplevel
if($LASTEXITCODE -ne 0){throw 'Repository not found'}
$manifest=Get-Content -Raw -LiteralPath (Join-Path $root 'patches/manifest.json') | ConvertFrom-Json
foreach($id in @('P001','P002','P003','P004','P005','P006')){
 $entry=@($manifest | Where-Object id -eq $id)
 if($entry.Count -ne 1){throw "Invalid manifest entry $id"}
 foreach($file in $entry[0].files){
  if(!(Test-Path -LiteralPath (Join-Path $root $file) -PathType Leaf)){throw "Missing $file"}
  if($file.EndsWith('.ps1')){
   $tokens=$null;$errors=$null
   [System.Management.Automation.Language.Parser]::ParseFile((Join-Path $root $file),[ref]$tokens,[ref]$errors)|Out-Null
   if($errors.Count){throw "Syntax error in $file : $errors"}
  }
 }
}
$backup=& "$PSScriptRoot/New-Backup.ps1" -Approved
git -C $root rev-parse --verify $backup
if($LASTEXITCODE -ne 0){throw 'Backup verification failed'}
& "$PSScriptRoot/Write-PatchHistory.ps1" -Id P003 -Mode Check -Outcome Success -Approved
$history=git -C $root rev-parse --path-format=absolute --git-path patch-history.jsonl
if($LASTEXITCODE -ne 0){throw 'History path failed'}
$last=Get-Content -LiteralPath $history -Tail 1 | ConvertFrom-Json
if($last.id -ne 'P003' -or $last.outcome -ne 'Success'){throw 'History verification failed'}
Write-Host 'Infrastructure checks passed; build validation remains separate.'
