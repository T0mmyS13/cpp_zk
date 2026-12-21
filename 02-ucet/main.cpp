#include <exception>
#include <iostream>

#include "Transformace.h"
#include "Ucet.h"

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Pouziti: " << argv[0] << " <soubor>\n";
        return 1;
    }

    try {
        Ucet ucet;
        ucet.Load(argv[1]);
        ucet.getPosledni() += " (overeno)";

        std::cout << "Celkem: " << ucet.getPocet() << '\n';
        std::cout << "VKLAD: " << ucet.getPocet(TypTransakce::VKLAD) << '\n';
        std::cout << "VYBER: " << ucet.getPocet(TypTransakce::VYBER) << '\n';
        std::cout << "POPLATEK: " << ucet.getPocet(TypTransakce::POPLATEK) << '\n';
        std::cout << "Zustatek: " << ucet.getZustatek() << '\n';

        // do <> se pise trida, ktera se dosadi za T
        const Ucet eura = ucet.TransformAll<NaEura>();
        const Ucet stovky = ucet.TransformAll<NaStovky>();

        std::cout << "\nPuvodni:\n" << ucet;
        std::cout << "\nNaEura:\n" << eura;
        std::cout << "\nNaStovky:\n" << stovky;
    } catch (const std::exception& ex) {
        std::cerr << "Chyba: " << ex.what() << '\n';
        return 1;
    }
    return 0;
}
