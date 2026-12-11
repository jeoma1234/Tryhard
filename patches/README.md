# Deferred patch workflow

No application patch is approved or applied by this commit.
Use a dedicated clean Git worktree for eventual execution. Each patch must contain a real unified diff and a corresponding audit note with acceptance tests. Do not mark proposals as prepared until their diff exists. Apply in dependency order, stop on conflict, and run Windows build and integration tests only after explicit approval.

References:
- https://learn.microsoft.com/en-us/dotnet/api/microsoft.powerfx.recalcengine?view=powerfx-sdk-latest (1.3.1)
- https://github.com/microsoft/Power-Fx (upstream main may differ from 1.3.1)

The 120-item audit is provisional; distinguish confirmed defects from enhancements.
