# Knihovna (cvičné, 40 b)

**[12b]** Načíst knihy `ZANR;pocet_stran;nazev` do tříd `Kniha` a `Knihovna`. Žánr je výčet `ROMAN`, `DETEKTIVKA`, `POEZIE`. Chyby s číslem řádku.

**[8b]** Copy a move, `+=` připojí text k názvu, `<<` vypíše `POEZIE 96 Kytice`.

**[12b]** `Transform<T>` mění znaky názvu: `VelkaPismena`, `Podtrzitka` (mezera → `_`). `TransformAll<T>`.

**[8b]** K poslední knize `+= " (pujceno)"`. Počty, součet stran, nejdelší kniha, výpis všech tří knihoven.

Kontrola: 5 knih, 2/2/1, součet 1260, nejdelší `ROMAN 352 Valka s mloky`.

Řešení: **jen hlavičky a `main.cpp`** (rychlejší varianta na zkoušku).
Překlad: `g++ -std=c++20 -Wall -Wextra main.cpp -o knihovna && ./knihovna knihy.txt`
