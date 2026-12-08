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
 return data; }();return lessons;
}
