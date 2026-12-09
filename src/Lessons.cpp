#include "Lessons.h"
#include "Practice.h"
const std::vector<Lesson>& Lessons(){
 static const std::vector<Lesson> lessons=[] { std::vector<Lesson> data={
 {L"1. Tekst",L"Tekst staat tussen dubbele aanhalingstekens.",L"Gebruik rechte aanhalingstekens.",L"Schrijf de tekst Hallo.",L"\"Hallo\""},
 {L"2. Getallen",L"Getallen hebben geen aanhalingstekens.",L"Gebruik een punt voor decimalen.",L"Schrijf het getal 2.5.",L"2.5"},
 {L"3. Optellen",L"Met + tel je getallen op.",L"Spaties zijn optioneel.",L"Tel 4 en 7 op.",L"4+7"},
 {L"4. Vermenigvuldigen",L"Met * vermenigvuldig je.",L"Gebruik geen letter x.",L"Vermenigvuldig 6 met 8.",L"6*8"},
 {L"5. Boolean",L"true en false zijn logische waarden.",L"Gebruik geen aanhalingstekens.",L"Schrijf de waarde waar.",L"true"},
 {L"6. Vergelijken",L"Met = vergelijk je waarden.",L"Een vergelijking geeft een boolean.",L"Vergelijk 5 met 5.",L"5=5"},
 {L"7. Tekst combineren",L"Met & voeg je tekst samen.",L"Spaties in tekst blijven behouden.",L"Combineer de teksten Hallo en Wereld.",L"\"Hallo\"&\"Wereld\""},
 {L"8. Set",L"Set(naam, waarde) schrijft een globale variabele in een gedragsformule.",L"Gebruik een komma tussen argumenten.",L"Geef varScore de waarde 10 met Set.",L"Set(varScore,10)"},
 {L"9. If",L"If(voorwaarde, waar, onwaar) kiest een resultaat.",L"De voorwaarde moet logisch zijn.",L"Gebruik If met true, tekst Ja en tekst Nee.",L"If(true,\"Ja\",\"Nee\")"},
 {L"10. Formuleketen",L"Een puntkomma scheidt gedragsformules.",L"Voer Set-opdrachten in volgorde uit.",L"Zet varA op 1 en daarna varB op 2.",L"Set(varA,1);Set(varB,2)"},
 {L"Examen 1",L"Pas de basis zelfstandig toe.",L"",L"Gebruik Set om varTotal de som van 8 en 9 te geven.",L"Set(varTotal,8+9)"}
 };
 AppendPractice(data);
 static const wchar_t* basics[]={
 L"Tekst is een gegevenstype voor woorden, namen en meldingen. Gebruik dubbele aanhalingstekens voor een vaste tekstwaarde. Voorbeeld: \"Welkom\" levert Welkom op. Zonder aanhalingstekens zoekt Power Fx naar een naam of variabele.",
 L"Getallen gebruik je voor berekeningen, prijzen en aantallen. In deze Academy gebruiken we een punt als decimaalteken. Voorbeeld: 3.75 is een getal; \"3.75\" is tekst. Gebruik Value om tekst naar een getal om te zetten.",
 L"De operator + berekent de som van twee getallen. Voorbeeld: 12 + 8 levert 20 op. Gebruik dit bijvoorbeeld om bedragen op te tellen. Voor tekst gebruik je & in plaats van +.",
 L"De operator * berekent een product. Voorbeeld: 3 * 5 levert 15 op. Vermenigvuldiging gaat voor optelling: 2 + 3 * 4 levert 14 op. Gebruik haakjes om de volgorde te veranderen.",
 L"Een Boolean is een logische waarde: true of false. Voorbeeld: 9 > 4 levert true op. Je kunt een Boolean rechtstreeks gebruiken als voorwaarde in If of als waarde van Visible. \"true\" is daarentegen tekst.",
 L"Met = vergelijk je twee waarden; het resultaat is een Boolean. Voorbeeld: 8 = 3 levert false op. Andere vergelijkingen zijn >, < en <> (niet gelijk). Gebruik = niet om een variabele te wijzigen.",
 L"Met & voeg je tekstwaarden samen. Voorbeeld: \"Goed\" & \" \" & \"morgen\" levert Goed morgen op. Een spatie moet je zelf toevoegen wanneer je woorden wilt scheiden.",
 L"Set(naam, waarde) wijzigt een globale variabele in een gedragsformule, bijvoorbeeld OnSelect. Voorbeeld: Set(varAantal, 3). Daarna kun je varAantal elders gebruiken. De naam staat niet tussen dubbele aanhalingstekens.",
 L"If(voorwaarde, resultaatWaar, resultaatOnwaar) kiest een resultaat. Voorbeeld: If(12 > 10, \"Hoog\", \"Laag\") levert Hoog op. De eerste ware voorwaarde bepaalt de uitkomst; zonder passende voorwaarde of standaardresultaat krijg je Blank.",
 L"Met een puntkomma voer je gedragsformules achter elkaar uit in de syntaxis van deze Academy. Voorbeeld: Set(varAantal, 2); Set(varAantal, varAantal + 1). De tweede actie gebruikt de gewijzigde waarde. In Power Apps hangt het scheidingsteken af van de taalinstelling."
 };
 for(size_t i=0;i<10&&i<data.size();++i)data[i].theory=basics[i];

 return data; }();return lessons;
}
