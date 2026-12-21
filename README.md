# KIV/CPP – příprava na zkoušku

Vlastní poznámky a vyřešené cvičné příklady. Všechno je C++20 a přeloží se v g++.

**Začni v [TAHAK.md](TAHAK.md)**: plán na 60 minut, kontrolní seznam, ukázky kódu, chyby na slidech.

## Příklady

| Složka | Co v ní je | Ukázka čeho |
|---|---|---|
| [01-vety](01-vety) | **vzorové zadání** z webu předmětu | čtení po znacích, `Transform` znaků |
| [02-ucet](02-ucet) | transakce | rozdělení `.h` + `.cpp`, `Transform` čísla |
| [03-knihovna](03-knihovna) | knihy | **jen hlavičky + main**, nejdelší prvek |
| [04-denik](04-denik) | záznamy logu | `Filter<T>`, šablona s číslem `MinDelka<N>`, `std::map` |
| [05-ukolnik](05-ukolnik) | úkoly | rozcvička bez šablon |
| [06-kosik](06-kosik) | zboží | nejmenší příklad šablony |
| [08-vstupy-z-minulych-let](08-vstupy-z-minulych-let) | **skutečné vstupy z minulých zkoušek** | 4 formáty souborů a jak je načíst |

Každá složka má `ZADANI.md`.

## Pořadí psaní (platí pro každé zadání)

1. **Kartička** (`Kniha.h`): výčet, členy, konstruktor, 5× `= default`, gettery, `+=`, `<<`
2. **Krabice** (`Knihovna.h`): `vector`, `Load`, `<<`
3. **`main.cpp`**: `argc`, `try/catch`, `Load`, výpis → **první překlad**
4. Počty, součty, hledání
5. **Šablona**: převodníky, `Transform<T>`, `TransformAll<T>`

Po každém bodu přeložit.

## Překlad

```bash
g++ -std=c++20 -Wall -Wextra *.cpp -o program && ./program vstup.txt
```

## Šablona v jedné větě

Kód s prázdným místem `T`, které překladač vyplní typem ze `<>` při volání. Všechny převodníky musí mít metodu se stejným jménem. Šablona patří celá do `.h`.
