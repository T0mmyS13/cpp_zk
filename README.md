# KIV/CPP – příprava na zkoušku

Vlastní poznámky a vyřešené cvičné příklady. Všechno je C++20, přeloží se v g++ bez varování.

**Jak to používat:** najdi v tabulkách níž, co chce zadání, a klikni na odkaz. Kód kopíruj přes tlačítko **Raw**. Soubor rychle najdeš klávesou **`t`** (napiš třeba `Kniha`).

---

## 1. Začátek zkoušky (prvních 5 minut)

1. Přečti celé zadání. Nejasnosti se zeptej zkoušejícího.
2. Podívej se na **vstupní soubor** a podle tabulky 2 vyber, odkud vezmeš `Load`.
3. V terminálu spusť `file data.txt`. Když píše **CRLF**, soubor je z Windows a při čtení přes `getline` musíš z konce řádku smazat `\r` (`pop_back`, je v každém `Load`).
4. Založ soubory podle [03-knihovna](03-knihovna): `Vec.h`, `Seznam.h`, `Transformace.h`, `main.cpp`.

### Pořadí psaní (po každém bodu přelož)

1. **Kartička** ([Kniha.h](03-knihovna/Kniha.h)): výčet, členy, konstruktor, 5× `= default`, gettery, `+=`, `<<`
2. **Krabice** ([Knihovna.h](03-knihovna/Knihovna.h)): `vector`, `Load`, `<<`
3. **main** ([main.cpp](03-knihovna/main.cpp)): `argc`, `try/catch`, `Load`, výpis → **první překlad**
4. Počty, součty, hledání
5. **Šablona**: [Transformace.h](03-knihovna/Transformace.h), `Transform<T>`, `TransformAll<T>`

```bash
g++ -std=c++20 -Wall -Wextra main.cpp -o program && ./program data.txt
```

---

## 2. Jak vypadá vstupní soubor → odkud vzít načítání

| Soubor vypadá takhle | Otevři | Jak se čte |
|---|---|---|
| `ROMAN;352;Valka s mloky` | [Knihovna.h](03-knihovna/Knihovna.h) → `Load` | `getline` po řádcích, pak 3× `getline` podle `;` |
| souvislý text s `.` a `?` | [01-vety/jeden-soubor/main.cpp](01-vety/jeden-soubor/main.cpp) → `Load` | po znacích `get(c)` |
| jedno číslo na řádek | [cisla.cpp](08-vstupy-z-minulych-let/cisla.cpp) | `while (f >> x)` |
| jedno slovo na řádek | [slova.cpp](08-vstupy-z-minulych-let/slova.cpp) | `while (f >> slovo)` |
| jeden záznam na několika řádcích | [osoby.cpp](08-vstupy-z-minulych-let/osoby.cpp) | `getline` několikrát za sebou |
| řádek začíná značkou (`in 5`, `st text`) | [prikazy.cpp](08-vstupy-z-minulych-let/prikazy.cpp) | první slovo `>>`, podle něj zbytek |
| `5.5:9.9` (dvojice) | [osoby.cpp](08-vstupy-z-minulych-let/osoby.cpp) | `getline` podle `:`, pak `std::stod` |

Ukázky skutečných vstupů z minulých let: [08-vstupy-z-minulych-let](08-vstupy-z-minulych-let).

---

## 3. Zadání říká → kde je hotový kód

| Zadání říká | Otevři | Hledej |
|---|---|---|
| ověřte cestu, zda nejde o složku | [Knihovna.h](03-knihovna/Knihovna.h) | začátek `Load` |
| chyba s číslem řádku | [Knihovna.h](03-knihovna/Knihovna.h) | `try` / `catch` uvnitř `Load` |
| neplatné číslo (`12a`, `-5`) | [Knihovna.h](03-knihovna/Knihovna.h) | `ParseStrany` |
| silně typovaný výčet | [Kniha.h](03-knihovna/Kniha.h) | `enum class` |
| výčet → text pro výpis | [Kniha.h](03-knihovna/Kniha.h) | `switch` v `operator<<` |
| text → výčet při načítání | [Knihovna.h](03-knihovna/Knihovna.h) | `ParseZanr` |
| úplná copy a move sémantika | [Kniha.h](03-knihovna/Kniha.h) | 5 řádků `= default` |
| copy a move napsané ručně | [TAHAK.md](TAHAK.md) | Ctrl+F `Copy a move` |
| přetěžte `+=` | [Kniha.h](03-knihovna/Kniha.h) | `operator+=` |
| přetěžte `<<` pro jednu věc | [Kniha.h](03-knihovna/Kniha.h) | `friend ... operator<<` |
| `<<` vypíše všechny prvky | [Knihovna.h](03-knihovna/Knihovna.h) | `operator<<` dole |
| do poslední věci přidejte… | [Knihovna.h](03-knihovna/Knihovna.h) | `getPosledni` |
| metoda parametrizovaná třídou, **mění znaky** | [Kniha.h](03-knihovna/Kniha.h) + [Transformace.h](03-knihovna/Transformace.h) | `Transform` |
| totéž, **mění číslo** | [Transakce.h](02-ucet/Transakce.h) + [Transformace.h](02-ucet/Transformace.h) | `Transform` |
| totéž nad všemi prvky | [Knihovna.h](03-knihovna/Knihovna.h) | `TransformAll` |
| vyber jen některé prvky | [06-kosik/main.cpp](06-kosik/main.cpp) | `Filter` |
| šablona s číslem (`MinDelka<10>`) | [filtry.h](04-denik/src/filtry.h) | `template<std::size_t N>` |
| kolik je kterého druhu (výčet) | [Knihovna.h](03-knihovna/Knihovna.h) | `getPocet(Zanr)` |
| kolik je čeho podle textu, abecedně | [denik.cpp](04-denik/src/denik.cpp) | `Get_Pocty_Modulu` (`std::map`) |
| součet | [Knihovna.h](03-knihovna/Knihovna.h) | `getSoucetStran` |
| nejdelší / největší prvek | [Knihovna.h](03-knihovna/Knihovna.h) | `getNejdelsi` |
| průměr, minimum, maximum | [cisla.cpp](08-vstupy-z-minulych-let/cisla.cpp) | `accumulate`, `minmax_element` |
| počet znaků / slov | [01-vety/rozdelene/src](01-vety/rozdelene/src) | `Get_Char_Count`, `Get_Word_Count` |
| víc druhů objektů, společný předek, `virtual` | [prikazy.cpp](08-vstupy-z-minulych-let/prikazy.cpp) | `class Polozka` |
| řazení, hledání, mazání z `vector` | [TAHAK.md](TAHAK.md) | Ctrl+F `Kontejnery a algoritmy` |
| hotový program k rozšíření | [TAHAK.md](TAHAK.md) | Ctrl+F `Kostra` |

---

## 4. Když něco nejde

| Problém | Kde |
|---|---|
| chybová hláška překladače | [TAHAK.md](TAHAK.md) → Ctrl+F `Časté chybové hlášky` |
| nevím syntaxi | [TAHAK.md](TAHAK.md) → Ctrl+F (`map`, `sort`, `lambda`, `unique_ptr`…) |
| program padá | přelož s `-g -fsanitize=address,undefined`, ukáže řádek |
| příklad ze slidů nefunguje | [TAHAK.md](TAHAK.md) → Ctrl+F `chyby na slidech` |
| šablona `undefined reference` | šablona musí být celá v `.h` |
| `"ROMAN" != "ROMAN"` | v řádku zůstalo `\r`, chybí `pop_back` |

---

## 5. Celé vyřešené příklady

| Složka | Co | Způsob rozdělení |
|---|---|---|
| [01-vety](01-vety) | **vzorové zadání z webu předmětu** | jeden soubor i `.h` + `.cpp` |
| [02-ucet](02-ucet) | transakce, převod částek | `.h` + `.cpp` |
| [03-knihovna](03-knihovna) | knihy, převod názvů | **jen `.h` + `main.cpp`** ← vzor na zkoušku |
| [04-denik](04-denik) | záznamy logu, filtry | `.h` + `.cpp`, nejvíc komentářů |
| [05-ukolnik](05-ukolnik) | rozcvička bez šablon | jeden soubor |
| [06-kosik](06-kosik) | nejmenší šablona | jeden soubor |
| [08-vstupy-z-minulych-let](08-vstupy-z-minulych-let) | načítání 4 formátů | malé samostatné programy |

Každá složka má `ZADANI.md` se zadáním a příkazem pro překlad.

## Šablona v jedné větě

Kód s prázdným místem `T`, které překladač vyplní typem napsaným do `<>` při volání. Všechny převodníky musí mít metodu se stejným jménem. Šablona patří celá do `.h`.
