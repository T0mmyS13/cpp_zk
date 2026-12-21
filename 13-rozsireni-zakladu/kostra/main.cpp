#include <iostream>

#include "Sklad.h"

int main(int argc, char** argv) {
    Sklad sklad;
    sklad.Load(argv[1]);

    std::cout << "Nacteno: " << sklad.Pocet() << std::endl;
    sklad.Odstran_Vyprodane();
    std::cout << "Po odstraneni vyprodanych: " << sklad.Pocet() << std::endl;
    std::cout << "Prumerna cena: " << sklad.Prumerna_Cena() << std::endl;
    sklad.Vypis();

    return 0;
}
