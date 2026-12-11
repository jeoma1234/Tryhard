[CmdletBinding(SupportsShouldProcess)]
param([switch]$Approved)
$ErrorActionPreference='Stop'
$root=git -C $PSScriptRoot rev-parse --show-toplevel
if($LASTEXITCODE -ne 0){throw 'No repository'}
if(!$Approved){throw 'Approval required'}
$status=git -C $root status --porcelain
if($LASTEXITCODE -ne 0 -or $status){throw 'Clean worktree required'}
$ref='refs/patch-backups/'+[guid]::NewGuid().ToString('N')
if($PSCmdlet.ShouldProcess($ref,'Save HEAD')){
 git -C $root update-ref $ref HEAD
 if($LASTEXITCODE -ne 0){throw 'Backup failed'}
 $ref
}
