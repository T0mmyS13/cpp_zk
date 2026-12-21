#include "Ucet.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

// Pomocna funkce: text -> vycet. Neznamy text je chyba.
static TypTransakce ParseTyp(const std::string& text) {
    if (text == "VKLAD") return TypTransakce::VKLAD;
    if (text == "VYBER") return TypTransakce::VYBER;
    if (text == "POPLATEK") return TypTransakce::POPLATEK;
    throw std::runtime_error("neznamy typ transakce: " + text);
}

// Pomocna funkce: text -> kladne cele cislo.
static unsigned int ParseCastka(const std::string& text) {
    // najdi prvni znak, ktery NENI cislice; npos = zadny takovy neni
    if (text.empty() || text.find_first_not_of("0123456789") != std::string::npos) {
        throw std::runtime_error("neplatna castka: " + text);
    }
    // 9 cislic se do unsigned int vzdy vejde
    if (text.size() > 9) {
        throw std::runtime_error("castka je moc velka: " + text);
    }
    const unsigned int castka = static_cast<unsigned int>(std::stoul(text));
    if (castka == 0) {
        throw std::runtime_error("castka musi byt kladna");
    }
    return castka;
}

void Ucet::Load(const std::filesystem::path& cesta) {
    if (!std::filesystem::exists(cesta)) {
        throw std::runtime_error("vstupni soubor neexistuje");
    }
    if (std::filesystem::is_directory(cesta)) {
        throw std::runtime_error("vstupni cesta je adresarem");
    }
    std::ifstream soubor(cesta);
    if (!soubor) {
        throw std::runtime_error("vstupni soubor nelze otevrit");
    }

    _transakce.clear();

    std::string radek;
    int cislo = 0;
    while (std::getline(soubor, radek)) {
        cislo++;                                      // pocitaji se i prazdne radky

        if (!radek.empty() && radek.back() == '\r') { // konce radku z Windows
            radek.pop_back();
        }
        if (radek.empty()) {
            continue;
        }

        // Rozdelit podle stredniku: dvakrat po ';', potreti zbytek radku.
        std::istringstream ss(radek);
        std::string typ, castka, popis;
        if (!std::getline(ss, typ, ';') ||
            !std::getline(ss, castka, ';') ||
            !std::getline(ss, popis)) {
            throw std::runtime_error("radek " + std::to_string(cislo) + ": chybi cast");
        }

        try {
            _transakce.push_back(Transakce(ParseTyp(typ), ParseCastka(castka), popis));
        } catch (const std::runtime_error& ex) {
            // chybu nezahodit, jen k ni pridat cislo radku a poslat dal
            throw std::runtime_error("radek " + std::to_string(cislo) + ": " + ex.what());
        }
    }
}

Transakce& Ucet::getPosledni() {
    if (_transakce.empty()) {
        throw std::runtime_error("ucet neobsahuje zadnou transakci");
    }
    return _transakce.back();
}

std::size_t Ucet::getPocet(TypTransakce type) const {
    std::size_t pocet = 0;
    for (const Transakce& t : _transakce) {
        if (t.getType() == type) {
            pocet++;
        }
    }
    return pocet;
}

long long Ucet::getZustatek() const {
    long long zustatek = 0;
    for (const Transakce& t : _transakce) {
        if (t.getType() == TypTransakce::VKLAD) {
            zustatek += t.getPrice();
        } else {
            zustatek -= t.getPrice();
        }
    }
    return zustatek;
}

std::ostream& operator<<(std::ostream& os, const Ucet& ucet) {
    for (const Transakce& t : ucet._transakce) {
        os << t << '\n';
    }
    return os;
}
