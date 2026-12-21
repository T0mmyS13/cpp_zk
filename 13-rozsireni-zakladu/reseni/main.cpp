#include <exception>
#include <iostream>

#include "Sklad.h"
#include "Transformace.h"

int main(int argc, char** argv) {
    // OPRAVA: bez parametru by argv[1] cetl mimo pole
    if (argc < 2 || argc > 3) {
        std::cerr << "Pouziti: " << argv[0] << " <vstup> [vystup]\n";
        return 1;
    }

    try {
        Sklad sklad;
        sklad.Load(argv[1]);

        std::cout << "Nacteno: " << sklad.Pocet() << '\n';
        sklad.Odstran_Vyprodane();
        std::cout << "Po odstraneni vyprodanych: " << sklad.Pocet() << '\n';
        std::cout << "Prumerna cena: " << sklad.Prumerna_Cena() << '\n';
        std::cout << "JIDLO / NAPOJE / DROGERIE: " << sklad.Pocet(Kategorie::JIDLO) << " / "
                  << sklad.Pocet(Kategorie::NAPOJE) << " / " << sklad.Pocet(Kategorie::DROGERIE) << '\n';

        sklad.Serad_Podle_Ceny();
        std::cout << "\nPodle ceny:\n" << sklad;
        std::cout << "\nSleva 10 %:\n" << sklad.TransformAll<Sleva10>();
        std::cout << "\nZdrazeni 20 %:\n" << sklad.TransformAll<Zdrazeni20>();

        if (argc == 3) {
            sklad.Uloz(argv[2]);
            std::cout << "\nUlozeno do " << argv[2] << '\n';
        }
    } catch (const std::exception& ex) {
        std::cerr << "Chyba: " << ex.what() << '\n';
        return 1;
    }
    return 0;
}
