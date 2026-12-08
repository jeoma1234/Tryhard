#include "Practice.h"
void AppendPractice(std::vector<Lesson>& data){
 struct Topic {const wchar_t* name;const wchar_t* explanation;const wchar_t* tip;const wchar_t* task;const wchar_t* answer;};
 const Topic topics[]={
 {L"Aftrekken",L"De operator - berekent een verschil.",L"De volgorde telt.",L"Trek 3 af van 12.",L"12-3"},
 {L"Delen",L"De operator / deelt twee getallen.",L"Deel nooit door nul.",L"Deel 20 door 4.",L"20/4"},
 {L"Haakjes",L"Haakjes bepalen de rekenvolgorde.",L"Bereken eerst de som.",L"Vermenigvuldig de som van 2 en 3 met 4.",L"(2+3)*4"},
 {L"Round",L"Round rondt af op een aantal decimalen.",L"Het tweede argument is het aantal decimalen.",L"Rond 3.14159 af op twee decimalen.",L"Round(3.14159,2)"},
 {L"RoundUp",L"RoundUp rondt weg van nul af.",L"Gebruik 0 voor gehele getallen.",L"Rond 2.1 naar boven af op nul decimalen.",L"RoundUp(2.1,0)"},
 {L"RoundDown",L"RoundDown rondt richting nul af.",L"Gebruik 0 voor gehele getallen.",L"Rond 2.9 naar beneden af.",L"RoundDown(2.9,0)"},
 {L"Abs",L"Abs geeft de absolute waarde.",L"Gebruik een negatief getal als argument.",L"Bereken de absolute waarde van -8.",L"Abs(-8)"},
 {L"Mod",L"Mod geeft de rest na deling.",L"Het tweede argument is de deler.",L"Bereken de rest van 17 gedeeld door 5.",L"Mod(17,5)"},
 {L"Min",L"Min geeft de kleinste waarde.",L"Scheid waarden met komma's.",L"Vind het minimum van 8, 3 en 6.",L"Min(8,3,6)"},
 {L"Max",L"Max geeft de grootste waarde.",L"Scheid waarden met komma's.",L"Vind het maximum van 8, 3 en 6.",L"Max(8,3,6)"},
 {L"Examen 2",L"Rekenen zonder hints.",L"",L"Rond het resultaat van 10 gedeeld door 3 af op twee decimalen.",L"Round(10/3,2)"},
 {L"Len",L"Len telt tekens in een tekst.",L"Spaties tellen mee.",L"Tel de tekens van Hallo.",L"Len(\"Hallo\")"},
 {L"Lower",L"Lower zet tekst om naar kleine letters.",L"Tekst staat tussen dubbele aanhalingstekens.",L"Zet ADMIN om naar kleine letters.",L"Lower(\"ADMIN\")"},
 {L"Upper",L"Upper zet tekst om naar hoofdletters.",L"Gebruik één tekstargument.",L"Zet admin om naar hoofdletters.",L"Upper(\"admin\")"},
 {L"Trim",L"Trim verwijdert overtollige spaties.",L"Trim laat één spatie tussen woorden.",L"Trim de tekst met spaties rond Hallo.",L"Trim(\" Hallo \")"},
 {L"Left",L"Left neemt tekens vanaf links.",L"Het tweede argument is het aantal tekens.",L"Neem de eerste drie tekens van Power.",L"Left(\"Power\",3)"},
 {L"Right",L"Right neemt tekens vanaf rechts.",L"Tel vanaf het einde.",L"Neem de laatste twee tekens van Power.",L"Right(\"Power\",2)"},
 {L"Mid",L"Mid neemt een deel vanaf een positie.",L"Posities beginnen bij 1.",L"Neem drie tekens van Power vanaf positie 2.",L"Mid(\"Power\",2,3)"},
 {L"Substitute",L"Substitute vervangt tekst.",L"Geef bron, oude en nieuwe tekst.",L"Vervang kat door hond in de tekst kat.",L"Substitute(\"kat\",\"kat\",\"hond\")"},
 {L"StartsWith",L"StartsWith controleert het begin van tekst.",L"Het resultaat is een boolean.",L"Controleer of Power begint met Pow.",L"StartsWith(\"Power\",\"Pow\")"},
 {L"EndsWith",L"EndsWith controleert het einde van tekst.",L"Het resultaat is een boolean.",L"Controleer of Power eindigt op er.",L"EndsWith(\"Power\",\"er\")"},
 {L"Examen 3",L"Tekstfuncties zonder hints.",L"",L"Zet de eerste drie tekens van Power om naar hoofdletters.",L"Upper(Left(\"Power\",3))"}
 };
 for(auto& t:topics)data.push_back({t.name,t.explanation,t.tip,t.task,t.answer});
}
