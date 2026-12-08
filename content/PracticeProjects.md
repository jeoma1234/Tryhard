# Praktijkprojecten

Gebruik Engelse Power Fx-functies, komma's tussen argumenten en puntdecimalen. De projecten hieronder zijn oefeningen voor een echte Canvas-app; niet alle controls zijn al beschikbaar in de lokale simulator.

## 1. Teller
Maak een label met `varCount` en een knop met `Set(varCount, Coalesce(varCount, 0) + 1)`. Voeg een resetknop toe. Test vanaf nul en na vijf klikken.

## 2. Btw-calculator
Gebruik `Round(Value(txtPrijs.Text) * 1.21, 2)`. Test 100, 0 en 12.50. Valideer lege en ongeldige invoer.

## 3. Takenlijst
Gebruik `Collect(Tasks, {Title: txtTask.Text, Done: false})`. Toon Tasks in een gallery en wijzig Done met Patch. Test toevoegen, wijzigen en verwijderen.

## 4. Productzoeker
Filter een lokale productcollectie met `Filter(Products, StartsWith(Name, txtSearch.Text))`. Test lege zoektekst en geen resultaten.

## 5. Eigenarenbeheer
Maak een formulier met naam en omgeving. Valideer verplichte velden, gebruik Patch en toon fouten met IfError. Gebruik fictieve gegevens.
