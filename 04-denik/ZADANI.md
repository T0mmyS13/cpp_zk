# Deník událostí (cvičné, 40 b)

**[12b]** Načíst `UROVEN;modul;zprava` do `Zaznam` a `Denik`. Úroveň je výčet `INFO`, `VAROVANI`, `CHYBA`. Chyby s číslem řádku.

**[8b]** Copy a move, `+=` k zprávě, `<<` vypíše `[CHYBA] databaze: Spojeni selhalo`.

**[12b]** `Filter<T>` vrací nový deník se záznamy, které podmínka pustí: `JenChyby`, `MinDelka<N>` (N je parametr šablony).

**[8b]** K poslednímu `+= " (konec)"`. Počty podle úrovně a podle modulu (abecedně, `std::map`), výpis původního a obou filtrů.

Řešení: jen hlavičky a `main.cpp`, hodně komentované.
Překlad: `g++ -std=c++20 -Wall -Wextra main.cpp -o denik && ./denik denik.txt`
