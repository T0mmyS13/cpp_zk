#include <cstdlib>
#include <exception>
#include <iostream>

#include "denik.h"
#include "filtry.h"

int main(int argc, char** argv) {
    // argv[0] = jmeno programu, argv[1] = prvni parametr, proto argc == 2
    if (argc != 2) {
        std::cerr << "Pouziti: " << argv[0] << " <soubor>" << std::endl;
        return EXIT_FAILURE;
    }

    try {
        Denik denik;
        denik.Load(argv[1]);

        // Zavola Zaznam::operator+=
        denik.Get_Posledni() += " (konec)";

        // Statistiky
        std::cout << "Celkem: " << denik.Get_Pocet() << '\n';
        std::cout << "INFO: " << denik.Get_Pocet(Zaznam::Uroven::INFO) << '\n';
        std::cout << "VAROVANI: " << denik.Get_Pocet(Zaznam::Uroven::VAROVANI) << '\n';
        std::cout << "CHYBA: " << denik.Get_Pocet(Zaznam::Uroven::CHYBA) << '\n';

        // Kazda polozka mapy je dvojice (klic, hodnota)
        for (const auto& [modul, pocet] : denik.Get_Pocty_Modulu()) {
            std::cout << "modul " << modul << ": " << pocet << '\n';
        }

        // Vypisy. Filter vraci novy denik, puvodni se nemeni.
        std::cout << "\nPuvodni denik:\n" << denik;
        std::cout << "\nJenChyby:\n" << denik.Filter<JenChyby>();
        std::cout << "\nMinDelka<10>:\n" << denik.Filter<MinDelka<10>>();
    } catch (const std::exception& ex) {
        // Sem skoci kazdy throw z bloku try.
        std::cerr << "Chyba: " << ex.what() << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
