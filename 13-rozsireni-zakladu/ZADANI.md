# Rozšíření hotového programu (vlastní cvičení)

Takhle může vypadat zkouška „se základem“: dostaneš fungující program, který má chyby a nedostatky, a máš ho opravit a rozšířit. Kostra je vymyšlená, ne od vyučujícího.

Výchozí program je ve složce `kostra`, řešení v `reseni`. **Nejdřív zkus kostru sám.**

Spuštění kostry: `g++ -std=c++20 -Wall -Wextra main.cpp -o sklad && ./sklad sklad.txt`

**[10b] 1. Opravy.** Kostra obsahuje chyby. Najdi je a oprav:
- vyprodané zboží se ne vždy odstraní
- průměrná cena je špatně
- program neuvolňuje paměť
- bez parametru nebo se špatným souborem program spadne nebo tiše nic neudělá
- makra v `config.h` nahraď typovanými konstantami

**[10b] 2. Kategorie.** Čtvrtý sloupec souboru je kategorie. Přidej silně typovaný výčet `Kategorie` (`JIDLO`, `NAPOJE`, `DROGERIE`), ulož ji do položky a vypiš počty podle kategorie.

**[12b] 3. Šablona.** `Polozka::Transform<T>` vrátí položku s převedenou cenou, `Sklad::TransformAll<T>` nový sklad. Převodníky `Sleva10` (−10 %) a `Zdrazeni20` (+20 %).

**[8b] 4. Řazení a uložení.** Seřaď sklad podle ceny (lambda). Je-li zadán druhý parametr, ulož sklad do tohoto souboru; chybu zápisu oznam a vrať nenulový kód.

## Jak hledat chyby v cizím kódu
1. Přečti `main` a projdi, co volá.
2. Přelož s `-Wall -Wextra` a přečti varování.
3. Přelož se sanitizerem: `g++ -std=c++20 -g -fsanitize=address,undefined main.cpp -o sklad`. Ukáže pády a úniky paměti i s řádkem.
4. Podezřelá místa: `erase` v cyklu, `new` bez `delete`, celočíselné dělení, `argv[1]` bez kontroly `argc`, `#define`, veřejná data.

## Kontrola
Po opravě: načteno 8, po odstranění vyprodaných 4, průměrná cena 40.25, kategorie 1 / 2 / 1.
