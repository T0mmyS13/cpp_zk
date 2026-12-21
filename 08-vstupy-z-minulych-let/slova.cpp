// Jedno slovo na radek. Zkus vypsat kazde treti slovo od prvniho.
// g++ -std=c++20 -Wall -Wextra slova.cpp -o slova && ./slova slova_2023_01_27.txt
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char** argv) {
    if (argc != 2) { std::cerr << "Pouziti: " << argv[0] << " <soubor>\n"; return 1; }
    std::ifstream f(argv[1]);
    if (!f) { std::cerr << "Chyba: soubor nelze otevrit\n"; return 1; }

    std::vector<std::string> slova;
    std::string slovo;
    while (f >> slovo) {          // >> preskoci mezery, konce radku i \r
        slova.push_back(slovo);
    }

    std::cout << "Pocet slov: " << slova.size() << '\n';
    for (std::size_t i = 0; i < slova.size(); i += 3) {
        std::cout << slova[i] << ' ';
    }
    std::cout << '\n';
}
