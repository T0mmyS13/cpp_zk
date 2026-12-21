# Vzorové zadání (z webu předmětu)

**[12b]** Implementujte program, který načte ze souboru text, rozparsuje ho na věty a rozpozná (podle interpunkčního znaménka) její druh. Každou větu uloží jako instanci třídy `Veta` do kontejneru `Text`.
- před načtením ověřte, zda je cesta platný soubor a zda nejde o složku (chybu oznamte na konzoli)
- text obsahuje pouze malá, velká písmena, mezery, tečku, otazník a čárku
- druh věty je silně typovaný výčet, který `Veta` přebírá např. v konstruktoru

**[8b]** `Veta` implementuje úplnou copy a move sémantiku. Přetěžuje `+=`, který připojí slovo na konec věty (před interpunkci). `Text` přetěžuje `<<` pro výstup všech vět.

**[12b]** `Veta` má metodu `Transform` parametrizovanou třídou, která transformuje znak, a vrací novou `Veta`. Třídy `UpperCaseTransformer` a `AlphabetShiftTransformer` (a–z, A–Z posun o 1). `Text` má `TransformAll`, vrací nový `Text`.

**[8b]** Název souboru je první parametr. Do poslední věty přidat `+=` slovo "amen". Vypsat statistiky (počet vět, podle druhu, počet znaků), aplikovat obě transformace a vypsat všechny texty.

Spuštění: `./cpp-zkouska loremipsum.txt`

## Řešení

Celé v `main.cpp`, jeden soubor s komentáři.

Překlad: `g++ -std=c++20 -Wall -Wextra main.cpp -o vety && ./vety loremipsum.txt`
