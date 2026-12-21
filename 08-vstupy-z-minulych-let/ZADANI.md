# Vstupní soubory z minulých zkoušek

Zadání k nim nemáme, jen data. Každý `.cpp` tady ukazuje jen načtení. **Celá cvičná řešení jsou ve složkách 09 až 12.** Všechny soubory mají konce řádků z Windows (`\r\n`), parsery s tím počítají.

| Soubor | Formát | Jak číst | Příklad |
|---|---|---|---|
| `osoby_2026_02_24.txt` (stejná data byla i 3. 2. 2022) | záznam po **6 řádcích**: id, jméno s mezerou, věk, výška, váha, `a:b` | `getline` 6× za sebou, `stod`, dvojici rozdělit podle `:` | `osoby.cpp` |
| `slova_2023_01_27.txt` | jedno slovo na řádek | `while (f >> slovo)` | `slova.cpp` |
| `cisla_2023_02_10.txt` | 950 desetinných čísel | `while (f >> x)` | `cisla.cpp` |
| `prikazy_2026_01_08.txt` | řádek začíná značkou `in` / `st` / `pt` | první slovo `>>`, podle něj zbytek | `prikazy.cpp` |

Pozor: v `osoby` je jméno s háčkem (`Perník`) a čísla jsou někdy celá (`180`), jindy desetinná.
