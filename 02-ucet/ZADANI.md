# Účet (cvičné, 40 b)

**[12b]** Načíst transakce `DRUH;castka;popis` do tříd `Transakce` a `Ucet`. Druh je výčet `VKLAD`, `VYBER`, `POPLATEK`. Ověřit cestu a složku, přeskočit prázdné řádky. Neznámý druh, chybějící část nebo neplatná částka (`12a`) je chyba s číslem řádku.

**[8b]** Copy a move, `+=` připojí text k popisu, `<<` pro `Ucet` vypíše `VYBER 830 Nakup potravin`.

**[12b]** `Transform<T>` mění částku: `NaEura` (děleno 25), `NaStovky` (dolů na stovky). `TransformAll<T>` pro `Ucet`.

**[8b]** K poslední transakci `+= " (overeno)"`. Počty celkem a podle druhu, zůstatek. Vypsat původní i oba převedené účty.

Kontrola: 5 transakcí, 2/2/1, zůstatek 9846.

Řešení: rozdělené `.h` + `.cpp`. Překlad: `g++ -std=c++20 -Wall -Wextra *.cpp -o ucet && ./ucet ucet.txt`
