// Jedno desetinne cislo na radek (na konci prazdny radek).
// g++ -std=c++20 -Wall -Wextra cisla.cpp -o cisla && ./cisla cisla_2023_02_10.txt
#include <algorithm>
#include <fstream>
#include <iostream>
#include <numeric>
#include <vector>

int main(int argc, char** argv) {
    if (argc != 2) { std::cerr << "Pouziti: " << argv[0] << " <soubor>\n"; return 1; }
    std::ifstream f(argv[1]);
    if (!f) { std::cerr << "Chyba: soubor nelze otevrit\n"; return 1; }

    std::vector<double> cisla;
    double x;
    while (f >> x) {              // skonci na konci souboru NEBO na necem, co neni cislo
        cisla.push_back(x);
    }
    if (!f.eof()) {               // nedocetli jsme do konce = byl tam nesmysl
        std::cerr << "Chyba: neplatne cislo za " << cisla.size() << ". hodnotou\n";
        return 1;
    }
    if (cisla.empty()) { std::cerr << "Chyba: soubor je prazdny\n"; return 1; }

    const double soucet = std::accumulate(cisla.begin(), cisla.end(), 0.0);   // 0.0, ne 0!
    const auto [mn, mx] = std::minmax_element(cisla.begin(), cisla.end());
    std::cout << "Pocet: " << cisla.size() << '\n'
              << "Prumer: " << soucet / cisla.size() << '\n'
              << "Min: " << *mn << " (index " << mn - cisla.begin() << ")\n"
              << "Max: " << *mx << " (index " << mx - cisla.begin() << ")\n";
}
