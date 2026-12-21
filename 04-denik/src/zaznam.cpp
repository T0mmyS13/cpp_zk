#include "zaznam.h"

// Cast za dvojteckou nastavi cleny rovnou pri vzniku objektu.
Zaznam::Zaznam(Uroven uroven, const std::string& modul, const std::string& zprava)
    : mUroven{ uroven }, mModul{ modul }, mZprava{ zprava } {
}

// "Zaznam::" rika, ze jde o metodu tridy Zaznam.
Zaznam& Zaznam::operator+=(const std::string& text) {
    mZprava += text;   // std::string uz += umi
    return *this;      // vrati tento (prave zmeneny) objekt
}

// Tady "Zaznam::" pred operator NENI, je to volna funkce.
std::ostream& operator<<(std::ostream& os, Zaznam::Uroven uroven) {
    switch (uroven) {
        case Zaznam::Uroven::INFO:
            os << "INFO";
            break;
        case Zaznam::Uroven::VAROVANI:
            os << "VAROVANI";
            break;
        case Zaznam::Uroven::CHYBA:
            os << "CHYBA";
            break;
    }
    return os;
}

// Vysledek: [CHYBA] server: Disk je plny
// Pise se do "os", ne do std::cout. Diky tomu to funguje i pro soubor.
std::ostream& operator<<(std::ostream& os, const Zaznam& zaznam) {
    os << '[' << zaznam.mUroven << "] " << zaznam.mModul << ": " << zaznam.mZprava;
    return os;         // aby slo psat << za sebou
}
