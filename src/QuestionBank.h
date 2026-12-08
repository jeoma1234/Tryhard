#pragma once
#include "Lessons.h"
#include <vector>
inline const std::vector<Lesson>& ExtraQuestions(){
 static const std::vector<Lesson> q={
 {L"Basis",L"",L"",L"Combineer A en B met &.",L"\"A\"&\"B\""},
 {L"Rekenen",L"",L"",L"Rond 8.765 af op twee decimalen.",L"Round(8.765,2)"},
 {L"Tekst",L"",L"",L"Zet Power om naar hoofdletters.",L"Upper(\"Power\")"},
 {L"Logica",L"",L"",L"Keer false om met Not.",L"Not(false)"},
 {L"Variabelen",L"",L"",L"Zet varTotal op 25.",L"Set(varTotal,25)"},
 {L"Controls",L"",L"",L"Lees de tekst van txtEmail.",L"txtEmail.Text"},
 {L"Datatypes",L"",L"",L"Converteer tekst 42 naar een getal.",L"Value(\"42\")"},
 {L"Datum",L"",L"",L"Maak 1 januari 2027.",L"Date(2027,1,1)"},
 {L"Records",L"",L"",L"Maak een record met veld Naam en waarde Eva.",L"{Naam:\"Eva\"}"},
 {L"Tabellen",L"",L"",L"Maak een tabel met Sequence van vier getallen.",L"Sequence(4)"},
 {L"Collecties",L"",L"",L"Maak collectie Tasks leeg.",L"Clear(Tasks)"},
 {L"Filter",L"",L"",L"Filter Products op Price groter dan 20.",L"Filter(Products,Price>20)"},
 {L"Sorteren",L"",L"",L"Sorteer Products op Price oplopend met Sort.",L"Sort(Products,Price,SortOrder.Ascending)"},
 {L"Transformatie",L"",L"",L"Selecteer alleen kolom Name uit Products.",L"ShowColumns(Products,Name)"},
 {L"Iteratie",L"",L"",L"Verdubbel Value voor elke rij van Sequence(3).",L"ForAll(Sequence(3),Value*2)"},
 {L"Gallery",L"",L"",L"Lees de geselecteerde rij van galProducts.",L"galProducts.Selected"},
 {L"Formulier",L"",L"",L"Verzend frmProduct.",L"SubmitForm(frmProduct)"},
 {L"Validatie",L"",L"",L"Test of txtEmail.Text leeg is.",L"IsBlank(txtEmail.Text)"},
 {L"Patch",L"",L"",L"Maak een product met Name Test in Products.",L"Patch(Products,Defaults(Products),{Name:\"Test\"})"},
 {L"Navigatie",L"",L"",L"Navigeer naar scrHome.",L"Navigate(scrHome)"},
 {L"Fouten",L"",L"",L"Gebruik IfError met Value(txtPrice.Text) en terugval 0.",L"IfError(Value(txtPrice.Text),0)"},
 {L"SharePoint",L"",L"",L"Vernieuw de gegevensbron Orders.",L"Refresh(Orders)"},
 {L"Dataverse",L"",L"",L"Zoek in Accounts het record met Name Contoso.",L"LookUp(Accounts,Name=\"Contoso\")"},
 {L"Delegation",L"",L"",L"Filter Accounts op Name beginnend met A.",L"Filter(Accounts,StartsWith(Name,\"A\"))"},
 {L"Componenten",L"",L"",L"Lees eigenschap Title van cmpHeader.",L"cmpHeader.Title"},
 {L"Named formulas",L"",L"",L"Bereken met With een totaal van prijs 10 maal 3.",L"With({prijs:10},prijs*3)"},
 {L"Performance",L"",L"",L"Tel de rijen van lokale collectie colItems.",L"CountRows(colItems)"},
 {L"Architectuur",L"",L"",L"Zet varActiveSection op Settings.",L"Set(varActiveSection,\"Settings\")"},
 {L"Project",L"",L"",L"Voeg taak Test toe aan Tasks met Done false.",L"Collect(Tasks,{Title:\"Test\",Done:false})"},
 {L"Eindproject",L"",L"",L"Filter Owners op OmgevingID gelijk aan varOmgevingID.",L"Filter(Owners,OmgevingID=varOmgevingID)"}
 };return q;
}
