#pragma once

#include <ostream>
#include <string>

// KARTICKA: jedna osoba (v souboru je na 6 radcich)
class Osoba {
private:
    int _id;
    std::string _jmeno;
    int _vek;
    double _vyska;   // cm
    double _vaha;    // kg
    double _a, _b;   // dvojice "a:b" ze souboru

public:
    Osoba(int id, const std::string& jmeno, int vek, double vyska, double vaha, double a, double b)
        : _id(id), _jmeno(jmeno), _vek(vek), _vyska(vyska), _vaha(vaha), _a(a), _b(b) {}

    Osoba(const Osoba& other) = default;
    Osoba(Osoba&& other) noexcept = default;
    Osoba& operator=(const Osoba& other) = default;
    Osoba& operator=(Osoba&& other) noexcept = default;
    ~Osoba() = default;

    int getId() const { return _id; }
    const std::string& getJmeno() const { return _jmeno; }
    int getVek() const { return _vek; }
    double getVyska() const { return _vyska; }
    double getVaha() const { return _vaha; }

    // BMI = vaha / (vyska v metrech)^2
    double getBMI() const {
        const double m = _vyska / 100.0;
        return _vaha / (m * m);
    }

    // podil a / b; pozor na 0:0 v souboru -> deleni nulou
    double getPodil() const {
        if (_b == 0.0) { return 0.0; }
        return _a / _b;
    }

    // pripoji text ke jmenu
    Osoba& operator+=(const std::string& text) {
        _jmeno += text;
        return *this;
    }

    // vrati novou osobu se zmenenymi znaky jmena
    template<typename T>
    Osoba Transform() const {
        T prevodnik;
        Osoba vysledek = *this;                   // kopie cele osoby
        for (char& c : vysledek._jmeno) {
            c = prevodnik.Zmen(c);
        }
        return vysledek;
    }

    // 4 | Miloslav Pernik | 69 let | 185.2 cm | 75 kg | 12:45.4
    friend std::ostream& operator<<(std::ostream& os, const Osoba& o) {
        os << o._id << " | " << o._jmeno << " | " << o._vek << " let | "
           << o._vyska << " cm | " << o._vaha << " kg | " << o._a << ':' << o._b;
        return os;
    }
};
