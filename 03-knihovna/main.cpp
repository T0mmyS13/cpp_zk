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

        std::cout << "\nAspon 250 stran: " << knihovna.Pocet_Aspon(250) << '\n';
        if (const Kniha* k = knihovna.Najdi(Zanr::POEZIE)) {
            std::cout << "Prvni poezie: " << *k << '\n';
        }

        knihovna.Serad_Podle_Stran();
        std::cout << "\nPodle stran:\n" << knihovna;
        knihovna.Serad_Podle_Nazvu();
        std::cout << "\nPodle nazvu:\n" << knihovna;
    } catch (const std::exception& ex) {
        std::cerr << "Chyba: " << ex.what() << '\n';
        return 1;
    }
    return 0;
}
