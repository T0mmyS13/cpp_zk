#pragma once

#include <cstddef>
#include <filesystem>
#include <fstream>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Transakce.h"

// Pomocna funkce: text -> vycet. Neznamy text je chyba.
// inline = funkce mimo tridu v hlavicce
inline TypTransakce ParseTyp(const std::string& text) {
    if (text == "VKLAD") return TypTransakce::VKLAD;
    if (text == "VYBER") return TypTransakce::VYBER;
    if (text == "POPLATEK") return TypTransakce::POPLATEK;
    throw std::runtime_error("neznamy typ transakce: " + text);
}

// Pomocna funkce: text -> kladne cele cislo.
inline unsigned int ParseCastka(const std::string& text) {
    // jen cislice a nejvys 9 znaku, aby se cislo veslo
    if (text.empty() || text.size() > 9 ||
        text.find_first_not_of("0123456789") != std::string::npos) {
        throw std::runtime_error("neplatna castka: " + text);
    }
    const unsigned int castka = static_cast<unsigned int>(std::stoul(text));
    if (castka == 0) {
        throw std::runtime_error("castka musi byt kladna");
    }
    return castka;
}

// KRABICE: seznam transakci
class Ucet {
private:
    std::vector<Transakce> _transakce;

public:
    void Load(const std::filesystem::path& cesta) {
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

            try {
                // dvakrat po ';', potreti zbytek radku
                std::istringstream ss(radek);
                std::string typ, castka, popis;
                if (!std::getline(ss, typ, ';') ||
                    !std::getline(ss, castka, ';') ||
                    !std::getline(ss, popis)) {
                    throw std::runtime_error("chybi cast");
                }
                _transakce.push_back(Transakce(ParseTyp(typ), ParseCastka(castka), popis));
            } catch (const std::runtime_error& ex) {
                // k chybe pridat cislo radku a poslat dal
                throw std::runtime_error("radek " + std::to_string(cislo) + ": " + ex.what());
            }
        }
    }

    // & = vraci primo posledni transakci, ne kopii
    Transakce& getPosledni() {
        if (_transakce.empty()) {
            throw std::runtime_error("ucet neobsahuje zadnou transakci");
        }
        return _transakce.back();
    }

    std::size_t getPocet() const { return _transakce.size(); }

    std::size_t getPocet(TypTransakce type) const {
        std::size_t pocet = 0;
        for (const Transakce& t : _transakce) {
            if (t.getType() == type) {
                pocet++;
            }
        }
        return pocet;
    }

    // vklady minus vybery a poplatky; muze byt zaporny, proto ne unsigned
    long long getZustatek() const {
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

    // Na kazdou transakci zavola Transform<T> a vysledky da do noveho uctu.
    template<typename T>
    Ucet TransformAll() const {
        Ucet vysledek;
        for (const Transakce& t : _transakce) {
            vysledek._transakce.push_back(t.Transform<T>());
        }
        return vysledek;
    }

    friend std::ostream& operator<<(std::ostream& os, const Ucet& ucet) {
        for (const Transakce& t : ucet._transakce) {
            os << t << '\n';
        }
        return os;
    }
};
