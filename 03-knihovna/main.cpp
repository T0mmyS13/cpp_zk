#include <exception>
#include <iostream>

#include "Knihovna.h"
#include "Transformace.h"

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Pouziti: " << argv[0] << " <soubor>\n";
        return 1;
    }

    try {
        Knihovna knihovna;
        knihovna.Load(argv[1]);
        knihovna.getPosledni() += " (pujceno)";

        std::cout << "Celkem: " << knihovna.getPocet() << '\n';
        std::cout << "ROMAN: " << knihovna.getPocet(Zanr::ROMAN) << '\n';
        std::cout << "DETEKTIVKA: " << knihovna.getPocet(Zanr::DETEKTIVKA) << '\n';
        std::cout << "POEZIE: " << knihovna.getPocet(Zanr::POEZIE) << '\n';
        std::cout << "Soucet stran: " << knihovna.getSoucetStran() << '\n';
        std::cout << "Nejdelsi: " << knihovna.getNejdelsi() << '\n';

        std::cout << "\nPuvodni:\n" << knihovna;
        std::cout << "\nVelka:\n" << knihovna.TransformAll<VelkaPismena>();
        std::cout << "\nPodtrzitka:\n" << knihovna.TransformAll<Podtrzitka>();
    } catch (const std::exception& ex) {
        std::cerr << "Chyba: " << ex.what() << '\n';
        return 1;
    }
    return 0;
}
