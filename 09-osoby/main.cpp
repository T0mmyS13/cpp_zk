#include <exception>
#include <iomanip>
#include <iostream>

#include "Podminky.h"
#include "Seznam.h"

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Pouziti: " << argv[0] << " <soubor>\n";
        return 1;
    }

    try {
        Seznam seznam;
        seznam.Load(argv[1]);
        seznam.getPosledni() += " (posledni)";

        std::cout << std::fixed << std::setprecision(1);   // desetinna cisla na 1 misto
        std::cout << "Pocet osob: " << seznam.getPocet() << '\n';
        std::cout << "Prumerny vek: " << seznam.getPrumernyVek() << '\n';
        std::cout << "Nejstarsi: " << seznam.getNejstarsi() << '\n';
        std::cout << "Mladsich nez 18: " << seznam.getPocetMladsich(18) << '\n';

        std::cout << "\nNadvaha (BMI > 25):\n" << seznam.Filter<Nadvaha>();
        std::cout << "\nDospeli, velkymi pismeny:\n"
                  << seznam.Filter<Dospely>().TransformAll<VelkaPismena>();

        seznam.SeradPodleVeku();
        std::cout << "\nPodle veku:\n" << seznam;
    } catch (const std::exception& ex) {
        std::cerr << "Chyba: " << ex.what() << '\n';
        return 1;
    }
    return 0;
}
