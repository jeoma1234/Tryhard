# Power Fx Academy
Nederlandstalige native Windows-leerapp (C++20/Win32), met Engelse Power Fx-syntax (en-US).

## Functies
300 lessen, 30 examens van vijf vragen, 300 afzonderlijke examenvragen, XP, ranking, herhaling, syntaxkleuring, suggesties, playground en drie mini-app-oefeningen. Voortgang en editorlettergrootte en thema worden lokaal bewaard.

## Bouwen
Vereist Windows, CMake 3.20+, Visual Studio C++ en .NET 8 SDK.
```powershell
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
dotnet publish engine/PowerFxHost.csproj -c Release -r win-x64 --self-contained true -o build/Release/engine
```
Start build/Release/PowerFxAcademy.exe en behoud de engine-map. GitHub Actions bouwt en verpakt beide onderdelen.

## Beperkingen
De engine draait per aanvraag; Canvas-controls en gedragsfuncties zijn niet volledig ondersteund. Contextafhankelijke oefeningen gebruiken voorbeeldantwoordvergelijking. De simulator is geen volledige Canvas-designer. Windows-build en runtime moeten worden geverifieerd voordat dit een release is.
