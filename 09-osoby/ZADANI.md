# Osoby (formát ze zkoušky 24. 2. 2026)

**Skutečné zadání nemáme**, jen vstupní soubor. Tohle je odhad ve stylu vzorového zadání.

Formát: jedna osoba na **6 řádcích** (id, jméno s mezerou, věk, výška v cm, váha v kg, dvojice `a:b`). Soubor má konce řádků z Windows.

**[12b]** Načíst do tříd `Osoba` a `Seznam`. Ověřit cestu, neúplnou osobu a špatnou dvojici hlásit jako chybu.

**[8b]** Copy a move, `+=` připojí text ke jménu, `<<` vypíše osobu i seznam.

**[12b]** `Filter<T>` (`Dospely`, `Nadvaha` podle BMI) a `TransformAll<T>` na jméno (`VelkaPismena`).

**[8b]** Statistiky: počet, průměrný věk, nejstarší, počet mladších 18. Seřadit podle věku.

## Na co si dát pozor
- `0:0` v souboru: dělení `a / b` by dělilo nulou (`getPodil` to hlídá)
- průměr: součet intů vydělit jako `double`, jinak se useknou desetiny
- `Perník` má háček: `VelkaPismena` ho nechá, jak je, a to je v pořádku

Novinky proti ostatním příkladům: čtení přes víc řádků, `std::stod`, lambdy v `accumulate`, `max_element`, `count_if`, `sort`.

Překlad: `g++ -std=c++20 -Wall -Wextra main.cpp -o osoby && ./osoby osoby.txt`
