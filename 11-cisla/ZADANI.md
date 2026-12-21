# Čísla (formát ze zkoušky 10. 2. 2023)

**Skutečné zadání nemáme**, jen 950 desetinných čísel, jedno na řádek.

**Odhad úkolů:** načíst, spočítat počet, průměr, minimum, maximum, kolik je nad hranicí, seřadit a převést šablonou `TransformAll<T>`.

## Co si zapamatovat
- čtení: `while (f >> x)`, `>>` sám přeskočí konce řádků i `\r`
- po cyklu `if (!f.eof())`: cyklus skončil dřív, takže v souboru je něco, co není číslo
- `std::accumulate(..., 0.0)`: s `0` by sčítal v celých číslech
- `std::min_element` / `max_element` vrací **iterátor**, hodnotu dá `*`
- `std::count_if` + lambda: kolik prvků splňuje podmínku
- seřadit **kopii**, ať se nerozbije původní pořadí

Překlad: `g++ -std=c++20 -Wall -Wextra main.cpp -o cisla && ./cisla cisla.txt`
