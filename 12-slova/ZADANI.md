# Slova (formát ze zkoušky 27. 1. 2023)

**Skutečné zadání nemáme**, jen 28 slov, jedno na řádek. Každé třetí slovo dává větu *never gonna give you up never gonna let you down*, takže úkol byl nejspíš ji najít.

**Odhad dalších úkolů:** počet slov, nejdelší slovo, kolikrát se slovo opakuje, počty podle délky, seřadit a odstranit duplicity, převést znaky šablonou.

## Co si zapamatovat
- čtení: `while (f >> slovo)`
- každé n-té: `for (i = 0; i < size; i += n)`
- seřadit bez duplicit: `sort`, pak `erase(unique(...), end())`
- počet výskytů: `std::count`
- počty podle čehokoli: `std::map`, `pocty[klic]++`
- `TransformAll` mění znaky: dva cykly, přes slova a v nich přes znaky

Překlad: `g++ -std=c++20 -Wall -Wextra main.cpp -o slova && ./slova slova.txt`
