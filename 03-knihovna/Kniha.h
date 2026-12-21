#pragma once

#include <ostream>
#include <string>

enum class Zanr { ROMAN, DETEKTIVKA, POEZIE };

class Kniha {
private:
    Zanr _zanr;
    unsigned int _strany;
    std::string _nazev;

public:
    Kniha(Zanr zanr, unsigned int strany, const std::string& nazev)
        : _zanr(zanr), _strany(strany), _nazev(nazev) {}

    Kniha(const Kniha& other) = default;
    Kniha(Kniha&& other) noexcept = default;
    Kniha& operator=(const Kniha& other) = default;
    Kniha& operator=(Kniha&& other) noexcept = default;
    ~Kniha() = default;

    Zanr getZanr() const { return _zanr; }
    unsigned int getStrany() const { return _strany; }
    const std::string& getNazev() const { return _nazev; }

    Kniha& operator+=(const std::string& text) {
        _nazev += text;
        return *this;
    }

    template<typename T>
    Kniha Transform() const {
        T prevodnik;
        std::string novy = _nazev;
        for (char& c : novy) {
            c = prevodnik.Zmen(c);
        }
        return Kniha(_zanr, _strany, novy);
    }

    friend std::ostream& operator<<(std::ostream& os, const Kniha& k) {
        switch (k._zanr) {
            case Zanr::ROMAN:      os << "ROMAN"; break;
            case Zanr::DETEKTIVKA: os << "DETEKTIVKA"; break;
            case Zanr::POEZIE:     os << "POEZIE"; break;
        }
        os << " " << k._strany << " " << k._nazev;
        return os;
    }
};
