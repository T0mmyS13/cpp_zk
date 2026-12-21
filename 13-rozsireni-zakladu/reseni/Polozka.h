#pragma once

#include <ostream>
#include <string>

#include "config.h"

// NOVE: kategorie jako silne typovany vycet
enum class Kategorie { JIDLO, NAPOJE, DROGERIE };

class Polozka {
private:                                   // OPRAVA: data nejsou verejna
    std::string _nazev;
    int _pocet;
    double _cena;
    Kategorie _kategorie;

public:
    // OPRAVA: inicializace za dvojteckou, text jako const &
    Polozka(const std::string& nazev, int pocet, double cena, Kategorie kategorie)
        : _nazev(nazev), _pocet(pocet), _cena(cena), _kategorie(kategorie) {}

    Polozka(const Polozka& other) = default;
    Polozka(Polozka&& other) noexcept = default;
    Polozka& operator=(const Polozka& other) = default;
    Polozka& operator=(Polozka&& other) noexcept = default;
    ~Polozka() = default;

    const std::string& getNazev() const { return _nazev; }
    int getPocet() const { return _pocet; }
    double getCena() const { return _cena; }
    Kategorie getKategorie() const { return _kategorie; }

    // OPRAVA: const, a cena je double, takze se neusekne
    double Cena_S_DPH() const { return _cena * (100 + DPH_Procent) / 100.0; }

    // NOVE: vrati polozku s prevedenou cenou
    template<typename T>
    Polozka Transform() const {
        T prevodnik;
        return Polozka(_nazev, _pocet, prevodnik.Zmen(_cena), _kategorie);
    }

    friend std::ostream& operator<<(std::ostream& os, const Polozka& p) {
        switch (p._kategorie) {
            case Kategorie::JIDLO:    os << "JIDLO"; break;
            case Kategorie::NAPOJE:   os << "NAPOJE"; break;
            case Kategorie::DROGERIE: os << "DROGERIE"; break;
        }
        os << ' ' << p._nazev << ' ' << p._pocet << " ks " << p._cena << " Kc";
        return os;
    }
};
