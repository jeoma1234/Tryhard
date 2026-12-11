$ErrorActionPreference='Stop'
$root=Split-Path $PSScriptRoot -Parent
$manifest=Get-Content (Join-Path $root 'manifest.json') -Raw | ConvertFrom-Json
foreach($p in $manifest){
 [pscustomobject]@{Id=$p.id;Title=$p.title;Status=$p.status;DiffExists=(Test-Path (Join-Path $root "pending/$($p.id).diff"))}
}
