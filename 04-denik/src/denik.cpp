#include "denik.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

// Pomocna funkce: text "CHYBA" -> hodnota Zaznam::Uroven::CHYBA
// static = je videt jen v tomto souboru
static Zaznam::Uroven Parse_Uroven(const std::string& text) {
    if (text == "INFO") {
        return Zaznam::Uroven::INFO;
    }
    if (text == "VAROVANI") {
        return Zaznam::Uroven::VAROVANI;
    }
    if (text == "CHYBA") {
        return Zaznam::Uroven::CHYBA;
    }
    throw std::runtime_error("neznama uroven: " + text);
}

void Denik::Load(const std::filesystem::path& cesta) {
    // 1. Overit cestu. throw funkci hned ukonci a chybu chyti main.
    if (!std::filesystem::exists(cesta)) {
        throw std::runtime_error("soubor neexistuje: " + cesta.string());
    }
    if (std::filesystem::is_directory(cesta)) {
        throw std::runtime_error("cesta je adresar: " + cesta.string());
    }

    // 2. Otevrit soubor. Zavre se sam na konci funkce.
    std::ifstream soubor{ cesta };
    if (!soubor) {
        throw std::runtime_error("soubor nelze otevrit: " + cesta.string());
    }

    // 3. Cist radek po radku.
    std::string radek;
    std::size_t cislo_radku = 0;
    while (std::getline(soubor, radek)) {
        cislo_radku++;                  // pocitaji se i prazdne radky

        if (radek.empty()) {
            continue;                   // preskocit na dalsi radek
        }

        // 4. Rozdelit radek podle stredniku.
        //    istringstream = cteni z textu stejne jako ze souboru
        std::istringstream iss{ radek };
        std::string uroven, modul, zprava;

        // Prvni dve cteni konci u ';', treti vezme zbytek radku i s mezerami.
        // Kdyz neco chybi, getline selze.
        if (!std::getline(iss, uroven, ';') ||
            !std::getline(iss, modul, ';') ||
            !std::getline(iss, zprava)) {
            throw std::runtime_error("radek " + std::to_string(cislo_radku) + ": chybi cast zaznamu");
        }

        // 5. Vytvorit zaznam primo ve vectoru.
        try {
            mZaznamy.emplace_back(Parse_Uroven(uroven), modul, zprava);
        } catch (const std::runtime_error& ex) {
            // doplnit k chybe cislo radku a poslat ji dal
            throw std::runtime_error("radek " + std::to_string(cislo_radku) + ": " + ex.what());
        }
    }
}

Zaznam& Denik::Get_Posledni() {
    // back() na prazdnem vectoru je nedefinovane chovani, proto kontrola
    if (mZaznamy.empty()) {
        throw std::runtime_error("denik je prazdny");
    }
    return mZaznamy.back();
}

std::size_t Denik::Get_Pocet(Zaznam::Uroven uroven) const {
    std::size_t pocet = 0;
    for (const Zaznam& zaznam : mZaznamy) {
        if (zaznam.Get_Uroven() == uroven) {
            pocet++;
        }
    }
    return pocet;
}

std::map<std::string, std::size_t> Denik::Get_Pocty_Modulu() const {
    std::map<std::string, std::size_t> pocty;
    for (const Zaznam& zaznam : mZaznamy) {
        // Kdyz modul v mape jeste neni, [] ho vytvori s nulou.
        pocty[zaznam.Get_Modul()]++;
    }
    return pocty;
}

std::ostream& operator<<(std::ostream& os, const Denik& denik) {
    for (const Zaznam& zaznam : denik.mZaznamy) {
        os << zaznam << '\n';           // pouzije << ze zaznam.cpp
    }
    return os;
}
