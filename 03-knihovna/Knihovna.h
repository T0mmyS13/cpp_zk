#pragma once

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Kniha.h"

inline Zanr ParseZanr(const std::string& text) {
    if (text == "ROMAN") return Zanr::ROMAN;
    if (text == "DETEKTIVKA") return Zanr::DETEKTIVKA;
    if (text == "POEZIE") return Zanr::POEZIE;
    throw std::runtime_error("neznamy zanr: " + text);
}

inline unsigned int ParseStrany(const std::string& text) {
    // jen cislice a nejvys 9, aby se cislo veslo
    if (text.empty() || text.size() > 9 ||
        text.find_first_not_of("0123456789") != std::string::npos) {
        throw std::runtime_error("neplatny pocet stran: " + text);
    }
    return std::stoi(text);
}

class Knihovna {
private:
    std::vector<Kniha> _knihy;

public:
    void Load(const std::filesystem::path& cesta) {
        if (!std::filesystem::exists(cesta)) {
            throw std::runtime_error("soubor neexistuje");
        }
        if (std::filesystem::is_directory(cesta)) {
            throw std::runtime_error("cesta je adresar");
        }
        std::ifstream soubor(cesta);
        if (!soubor) {
            throw std::runtime_error("soubor nelze otevrit");
        }

        std::string radek;
        int cislo = 0;
        while (std::getline(soubor, radek)) {
            cislo++;
            if (!radek.empty() && radek.back() == '\r') { radek.pop_back(); }
            if (radek.empty()) { continue; }

            try {
                std::istringstream ss(radek);
                std::string zanr, strany, nazev;
                if (!std::getline(ss, zanr, ';') ||
                    !std::getline(ss, strany, ';') ||
                    !std::getline(ss, nazev)) {
                    throw std::runtime_error("chybi cast");
                }
                _knihy.push_back(Kniha(ParseZanr(zanr), ParseStrany(strany), nazev));
            } catch (const std::runtime_error& ex) {
                throw std::runtime_error("radek " + std::to_string(cislo) + ": " + ex.what());
            }
        }
    }

    Kniha& getPosledni() {
        if (_knihy.empty()) { throw std::runtime_error("knihovna je prazdna"); }
        return _knihy.back();
    }

    const Kniha& getNejdelsi() const {
        if (_knihy.empty()) { throw std::runtime_error("knihovna je prazdna"); }
        const Kniha* nejdelsi = &_knihy.front();
        for (const Kniha& k : _knihy) {
            if (k.getStrany() > nejdelsi->getStrany()) { nejdelsi = &k; }
        }
        return *nejdelsi;
    }

    std::size_t getPocet() const { return _knihy.size(); }

    std::size_t getPocet(Zanr zanr) const {
        std::size_t pocet = 0;
        for (const Kniha& k : _knihy) {
            if (k.getZanr() == zanr) { pocet++; }
        }
        return pocet;
    }

    std::size_t getSoucetStran() const {
        std::size_t soucet = 0;
        for (const Kniha& k : _knihy) { soucet += k.getStrany(); }
        return soucet;
    }

    // ===== RAZENI A HLEDANI S LAMBDOU =====
    // Lambda = mala funkce napsana primo na miste:
    //   [zachycene promenne](parametry) { telo }
    // sort ji vola pro dvojice knih a pta se: "ma byt a pred b?"

    // podle poctu stran, od nejmensiho
    void Serad_Podle_Stran() {
        std::sort(_knihy.begin(), _knihy.end(),
                  [](const Kniha& a, const Kniha& b) { return a.getStrany() < b.getStrany(); });
    }

    // podle nazvu, abecedne (string umi < sam)
    void Serad_Podle_Nazvu() {
        std::sort(_knihy.begin(), _knihy.end(),
                  [](const Kniha& a, const Kniha& b) { return a.getNazev() < b.getNazev(); });
    }

    // kolik knih ma aspon "min" stran; [min] = lambda si vezme promennou zvenku
    std::size_t Pocet_Aspon(unsigned int min) const {
        return std::count_if(_knihy.begin(), _knihy.end(),
                             [min](const Kniha& k) { return k.getStrany() >= min; });
    }

    // prvni kniha zadaneho zanru; nullptr = zadna takova neni
    const Kniha* Najdi(Zanr zanr) const {
        auto it = std::find_if(_knihy.begin(), _knihy.end(),
                               [zanr](const Kniha& k) { return k.getZanr() == zanr; });
        if (it == _knihy.end()) { return nullptr; }
        return &*it;   // *it = kniha, & = jeji adresa
    }

    template<typename T>
    Knihovna TransformAll() const {
        Knihovna vysledek;
        for (const Kniha& k : _knihy) {
            vysledek._knihy.push_back(k.Transform<T>());
        }
        return vysledek;
    }

    friend std::ostream& operator<<(std::ostream& os, const Knihovna& knihovna) {
        for (const Kniha& k : knihovna._knihy) { os << k << '\n'; }
        return os;
    }
};
