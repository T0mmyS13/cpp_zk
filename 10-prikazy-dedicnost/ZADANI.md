# Příkazy s dědičností (formát ze zkoušky 8. 1. 2026)

**Skutečné zadání nemáme**, jen vstupní soubor. Tohle je odhad.

Formát: řádek začíná značkou `in <cislo>`, `st <text>` nebo `pt <x> <y>`. Tři druhy věcí v jednom seznamu skoro jistě znamenají **dědičnost**.

**[12b]** Předek `Polozka`, potomci `Cislo`, `Text`, `Bod`. Načíst do `Seznam` (`vector<unique_ptr<Polozka>>`). Neznámá značka nebo chybějící hodnota je chyba s číslem řádku.

**[8b]** `<<` pro položku (přes virtuální `Vypis`) i pro seznam. `operator+` pro dva body.

**[12b]** Statistiky přes virtuální metody: počty podle druhu, součet čísel, všechny texty poskládané do věty.

**[8b]** Součet všech bodů (potřebuje `dynamic_cast` na `Bod`).

## Co si zapamatovat
- předek: `virtual ~Polozka() = default;` a metody `= 0`
- potomek: `: public Polozka` a u metod `override`
- seznam: `std::vector<std::unique_ptr<Polozka>>`, plnit přes `std::make_unique<Cislo>(h)`
- volání: `p->Vypis(os)`, zavolá se verze správného potomka
- **virtuální metoda s výchozí verzí** (`Get_Text` vrátí `""`): potomek ji přepíše, jen když se ho týká. Díky tomu se nemusíš ptát na typ.
- **`dynamic_cast`**: když opravdu potřebuješ konkrétního potomka. Vrací `nullptr`, když to není on.
- `Seznam` **nejde kopírovat** (`unique_ptr`), jen přesouvat. Copy je proto `= delete`.

Překlad: `g++ -std=c++20 -Wall -Wextra main.cpp -o prikazy && ./prikazy prikazy.txt`
