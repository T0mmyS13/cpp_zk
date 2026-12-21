#pragma once

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <numeric>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Osoba.h"

// precte jeden radek a smaze \r z Windows; false = konec souboru
inline bool Radek(std::istream& is, std::string& radek) {
    if (!std::getline(is, radek)) return false;
    if (!radek.empty() && radek.back() == '\r') radek.pop_back();
    return true;
}

// KRABICE: seznam osob
class Seznam {
private:
    std::vector<Osoba> _osoby;

public:
    void Load(const std::filesystem::path& cesta) {
        if (!std::filesystem::exists(cesta)) throw std::runtime_error("soubor neexistuje");
        if (std::filesystem::is_directory(cesta)) throw std::runtime_error("cesta je adresar");
        std::ifstream f(cesta);
        if (!f) throw std::runtime_error("soubor nelze otevrit");

        std::string id, jmeno, vek, vyska, vaha, dvojice;
        // 6 radku = 1 osoba; kdyz neni ani id, soubor skoncil
        while (Radek(f, id)) {
            if (id.empty()) continue;
            if (!Radek(f, jmeno) || !Radek(f, vek) || !Radek(f, vyska) ||
                !Radek(f, vaha) || !Radek(f, dvojice)) {
                throw std::runtime_error("neuplna osoba s id " + id);
            }
            try {
                // "5.5:9.9" -> podle ':'
                std::istringstream ss(dvojice);
                std::string a, b;
                if (!std::getline(ss, a, ':') || !std::getline(ss, b)) {
                    throw std::runtime_error("spatna dvojice " + dvojice);
                }
                // stoi = cele cislo, stod = desetinne
                _osoby.push_back(Osoba(std::stoi(id), jmeno, std::stoi(vek),
                                       std::stod(vyska), std::stod(vaha),
                                       std::stod(a), std::stod(b)));
            } catch (const std::exception& ex) {
                throw std::runtime_error("osoba " + id + ": " + ex.what());
            }
        }
    }

    Osoba& getPosledni() {
        if (_osoby.empty()) throw std::runtime_error("seznam je prazdny");
        return _osoby.back();
    }

    std::size_t getPocet() const { return _osoby.size(); }

    double getPrumernyVek() const {
        if (_osoby.empty()) return 0.0;
        const int soucet = std::accumulate(_osoby.begin(), _osoby.end(), 0,
            [](int s, const Osoba& o) { return s + o.getVek(); });
        return static_cast<double>(soucet) / _osoby.size();   // jinak celociselne deleni
    }

    // nejstarsi osoba: max_element s lambdou "je a mensi nez b?"
    const Osoba& getNejstarsi() const {
        if (_osoby.empty()) throw std::runtime_error("seznam je prazdny");
        return *std::max_element(_osoby.begin(), _osoby.end(),
            [](const Osoba& a, const Osoba& b) { return a.getVek() < b.getVek(); });
    }

    // kolik osob je mladsich nez hranice
    std::size_t getPocetMladsich(int hranice) const {
        return std::count_if(_osoby.begin(), _osoby.end(),
            [hranice](const Osoba& o) { return o.getVek() < hranice; });
    }

    void SeradPodleVeku() {
        std::sort(_osoby.begin(), _osoby.end(),
            [](const Osoba& a, const Osoba& b) { return a.getVek() < b.getVek(); });
    }

    void SeradPodleJmena() {
        std::sort(_osoby.begin(), _osoby.end(),
            [](const Osoba& a, const Osoba& b) { return a.getJmeno() < b.getJmeno(); });
    }

    // novy seznam jen s osobami, ktere podminka T pusti
    template<typename T>
    Seznam Filter() const {
        T podminka;
        Seznam vysledek;
        for (const Osoba& o : _osoby) {
            if (podminka.Plati(o)) vysledek._osoby.push_back(o);
        }
        return vysledek;
    }

    template<typename T>
    Seznam TransformAll() const {
        Seznam vysledek;
        for (const Osoba& o : _osoby) vysledek._osoby.push_back(o.Transform<T>());
        return vysledek;
    }

    friend std::ostream& operator<<(std::ostream& os, const Seznam& s) {
        for (const Osoba& o : s._osoby) os << o << '\n';
        return os;
    }
};
