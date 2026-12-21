#include <exception>
#include <iostream>

#include "Seznam.h"

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Pouziti: " << argv[0] << " <soubor>\n";
        return 1;
    }

    try {
        Seznam seznam;
        seznam.Load(argv[1]);

        std::cout << "Celkem: " << seznam.Get_Pocet() << '\n';
        std::cout << "Cisla: " << seznam.Get_Pocet(Druh::CISLO) << '\n';
        std::cout << "Texty: " << seznam.Get_Pocet(Druh::TEXT) << '\n';
        std::cout << "Body: " << seznam.Get_Pocet(Druh::BOD) << '\n';
        std::cout << "Soucet cisel: " << seznam.Get_Soucet_Cisel() << '\n';
        std::cout << "Soucet bodu: " << seznam.Get_Soucet_Bodu() << '\n';
        std::cout << "Veta: " << seznam.Get_Veta() << '\n';

        std::cout << "\nVse:\n" << seznam;
    } catch (const std::exception& ex) {
        std::cerr << "Chyba: " << ex.what() << '\n';
        return 1;
    }
    return 0;
}
