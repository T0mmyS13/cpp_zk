#pragma once

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Polozka.h"

inline Kategorie Parse_Kategorie(const std::string& text) {
    if (text == "JIDLO") return Kategorie::JIDLO;
    if (text == "NAPOJE") return Kategorie::NAPOJE;
    if (text == "DROGERIE") return Kategorie::DROGERIE;
    throw std::runtime_error("neznama kategorie: " + text);
}

inline int Parse_Cislo(const std::string& text) {
    if (text.empty() || text.size() > 9 || text.find_first_not_of("0123456789") != std::string::npos) {
        throw std::runtime_error("neplatne cislo: " + text);
    }
    return std::stoi(text);
}

class Sklad {
private:
    // OPRAVA: vector<Polozka*> s new se nikdy nemazal (unik pameti).
    // Objekty primo ve vectoru se uklidi samy.
    std::vector<Polozka> _polozky;

public:
    void Load(const std::filesystem::path& cesta) {
        // OPRAVA: kontrola cesty a otevreni
        if (!std::filesystem::exists(cesta)) throw std::runtime_error("soubor neexistuje");
        if (std::filesystem::is_directory(cesta)) throw std::runtime_error("cesta je adresar");
        std::ifstream f(cesta);
        if (!f) throw std::runtime_error("soubor nelze otevrit");

        std::string radek;
        int cislo = 0;
        while (std::getline(f, radek)) {
            cislo++;
            if (!radek.empty() && radek.back() == '\r') radek.pop_back();   // OPRAVA: Windows
            if (radek.empty()) continue;                                    // OPRAVA: prazdne radky
            try {
                std::istringstream ss(radek);
                std::string nazev, pocet, cena, kategorie;
                if (!std::getline(ss, nazev, ';') || !std::getline(ss, pocet, ';') ||
                    !std::getline(ss, cena, ';') || !std::getline(ss, kategorie)) {
                    throw std::runtime_error("chybi cast");
                }
                if (static_cast<int>(_polozky.size()) >= Max_Polozek) {
                    throw std::runtime_error("prilis mnoho polozek");
                }
                _polozky.emplace_back(nazev, Parse_Cislo(pocet), Parse_Cislo(cena), Parse_Kategorie(kategorie));
            } catch (const std::exception& ex) {
                throw std::runtime_error("radek " + std::to_string(cislo) + ": " + ex.what());
            }
        }
    }

    // OPRAVA: erase uvnitr for s ++it preskakoval prvky a mohl vyjet za konec
    void Odstran_Vyprodane() {
        std::erase_if(_polozky, [](const Polozka& p) { return p.getPocet() == 0; });
    }

    // OPRAVA: int / size_t delilo celociselne; prazdny sklad delil nulou
    double Prumerna_Cena() const {
        if (_polozky.empty()) return 0.0;
        double soucet = 0.0;
        for (const Polozka& p : _polozky) soucet += p.getCena();
        return soucet / _polozky.size();
    }

    std::size_t Pocet() const { return _polozky.size(); }

    // NOVE: pocty podle kategorie
    std::size_t Pocet(Kategorie k) const {
        return std::count_if(_polozky.begin(), _polozky.end(),
                             [k](const Polozka& p) { return p.getKategorie() == k; });
    }

    // NOVE: razeni lambdou
    void Serad_Podle_Ceny() {
        std::sort(_polozky.begin(), _polozky.end(),
                  [](const Polozka& a, const Polozka& b) { return a.getCena() < b.getCena(); });
    }

    template<typename T>
    Sklad TransformAll() const {
        Sklad vysledek;
        for (const Polozka& p : _polozky) vysledek._polozky.push_back(p.Transform<T>());
        return vysledek;
    }

    // NOVE: ulozeni do souboru s kontrolou chyby zapisu
    void Uloz(const std::filesystem::path& cesta) const {
        std::ofstream f(cesta);
        if (!f) throw std::runtime_error("soubor nelze otevrit pro zapis: " + cesta.string());
        f << *this;
        f.flush();
        if (!f) throw std::runtime_error("zapis selhal");
    }

    // OPRAVA: Vypis() psal jen na cout, << funguje i do souboru
    friend std::ostream& operator<<(std::ostream& os, const Sklad& s) {
        for (const Polozka& p : s._polozky) os << p << '\n';
        return os;
    }
};
