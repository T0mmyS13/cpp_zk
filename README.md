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
| souvislý text s `.` a `?` | [01-vety/main.cpp](01-vety/main.cpp) → `Load` | po znacích `get(c)` |
| jedno číslo na řádek | [11-cisla/main.cpp](11-cisla/main.cpp) → `Load` | `while (f >> x)` |
| jedno slovo na řádek | [12-slova/main.cpp](12-slova/main.cpp) → `Load` | `while (f >> slovo)` |
| jeden záznam na několika řádcích | [09-osoby/Seznam.h](09-osoby/Seznam.h) → `Load` | `getline` několikrát za sebou |
| řádek začíná značkou (`in 5`, `st text`) | [10-prikazy-dedicnost/Seznam.h](10-prikazy-dedicnost/Seznam.h) → `Load` | první slovo `>>`, podle něj zbytek |
| `5.5:9.9` (dvojice) | [09-osoby/Seznam.h](09-osoby/Seznam.h) | `getline` podle `:`, pak `std::stod` |

Skutečné vstupy z minulých let jsou v [08-vstupy-z-minulych-let](08-vstupy-z-minulych-let), celá cvičná řešení nad nimi ve složkách 09 až 12.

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
| šablona s číslem (`MinDelka<10>`) | [filtry.h](04-denik/filtry.h) | `template<std::size_t N>` |
| kolik je kterého druhu (výčet) | [Knihovna.h](03-knihovna/Knihovna.h) | `getPocet(Zanr)` |
| kolik je čeho podle textu, abecedně | [denik.h](04-denik/denik.h) | `Get_Pocty_Modulu` (`std::map`) |
| součet | [Knihovna.h](03-knihovna/Knihovna.h) | `getSoucetStran` |
| nejdelší / největší prvek | [Knihovna.h](03-knihovna/Knihovna.h) | `getNejdelsi` |
| průměr, minimum, maximum | [11-cisla/main.cpp](11-cisla/main.cpp) | `accumulate`, `min_element` |
| počet znaků | [01-vety/main.cpp](01-vety/main.cpp) | `Get_Pocet_Znaku` |
| **seřadit** podle čísla / textu | [Knihovna.h](03-knihovna/Knihovna.h) | `Serad_Podle_Stran`, `Serad_Podle_Nazvu` |
| kolik splňuje podmínku (lambda) | [Knihovna.h](03-knihovna/Knihovna.h) | `Pocet_Aspon` (`count_if`) |
| najít první, který splňuje podmínku | [Knihovna.h](03-knihovna/Knihovna.h) | `Najdi` (`find_if`) |
| největší podle něčeho (lambda) | [09-osoby/Seznam.h](09-osoby/Seznam.h) | `getNejstarsi` (`max_element`) |
| průměr z členů objektů | [09-osoby/Seznam.h](09-osoby/Seznam.h) | `getPrumernyVek` |
| každé n-té, bez duplicit, počty podle délky | [12-slova/main.cpp](12-slova/main.cpp) | `Kazde`, `Unikatni`, `Pocty_Podle_Delky` |
| víc druhů objektů, společný předek, `virtual` | [10-prikazy-dedicnost/Polozky.h](10-prikazy-dedicnost/Polozky.h) | `class Polozka` |
| statistiky přes virtuální metody, `dynamic_cast` | [10-prikazy-dedicnost/Seznam.h](10-prikazy-dedicnost/Seznam.h) | `Get_Veta`, `Get_Soucet_Bodu` |
| `operator+` pro dva objekty | [10-prikazy-dedicnost/Polozky.h](10-prikazy-dedicnost/Polozky.h) | `Bod operator+` |
| mazání z `vector` podle podmínky | [13-rozsireni-zakladu/reseni/Sklad.h](13-rozsireni-zakladu/reseni/Sklad.h) | `Odstran_Vyprodane` (`erase_if`) |
| uložit do souboru | [13-rozsireni-zakladu/reseni/Sklad.h](13-rozsireni-zakladu/reseni/Sklad.h) | `Uloz` |
| řazení, hledání v taháku | [TAHAK.md](TAHAK.md) | Ctrl+F `Kontejnery a algoritmy` |
| hotový program k opravě a rozšíření | [13-rozsireni-zakladu](13-rozsireni-zakladu) | `ZADANI.md`, sekce Jak hledat chyby |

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
| [01-vety](01-vety) | **vzorové zadání z webu předmětu** | jeden soubor |
| [02-ucet](02-ucet) | transakce, převod částek | jen `.h` + `main.cpp` |
| [03-knihovna](03-knihovna) | knihy, převod názvů | **jen `.h` + `main.cpp`** ← vzor na zkoušku |
| [04-denik](04-denik) | záznamy logu, filtry | jen `.h` + `main.cpp`, nejvíc komentářů |
| [05-ukolnik](05-ukolnik) | rozcvička bez šablon | jeden soubor |
| [06-kosik](06-kosik) | nejmenší šablona | jeden soubor |
| [08-vstupy-z-minulych-let](08-vstupy-z-minulych-let) | skutečné vstupy z minulých let, jen načítání | malé samostatné programy |
| [09-osoby](09-osoby) | **formát z 24. 2. 2026**: osoba na 6 řádcích | jen `.h` + `main.cpp` |
| [10-prikazy-dedicnost](10-prikazy-dedicnost) | **formát z 8. 1. 2026**: dědičnost | jen `.h` + `main.cpp` |
| [11-cisla](11-cisla) | formát z 10. 2. 2023: čísla | jeden soubor |
| [12-slova](12-slova) | formát z 27. 1. 2023: slova | jeden soubor |
| [13-rozsireni-zakladu](13-rozsireni-zakladu) | **cizí program s chybami**: opravit a rozšířit | kostra + řešení |

Každá složka má `ZADANI.md` se zadáním a příkazem pro překlad.

## Šablona v jedné větě

Kód s prázdným místem `T`, které překladač vyplní typem napsaným do `<>` při volání. Všechny převodníky musí mít metodu se stejným jménem. Šablona patří celá do `.h`.
