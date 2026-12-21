#pragma once

#include <cstddef>
#include <filesystem>
#include <ostream>
#include <vector>

#include "Transakce.h"

// KRABICE: seznam transakci
class Ucet {
private:
    std::vector<Transakce> _transakce;

    // Konstruktor ani destruktor psat nemusis, vector se uklidi sam.

public:
    void Load(const std::filesystem::path& cesta);

    // & = vraci primo posledni transakci v seznamu, ne kopii
    Transakce& getPosledni();

    std::size_t getPocet() const { return _transakce.size(); }
    std::size_t getPocet(TypTransakce type) const;

    // vklady minus vybery a poplatky; muze byt zaporny, proto ne unsigned
    long long getZustatek() const;

    // Na kazdou transakci zavola Transform<T> a vysledky da do noveho uctu.
    template<typename T>
    Ucet TransformAll() const {
        Ucet vysledek;
        for (const Transakce& t : _transakce) {
            vysledek._transakce.push_back(t.Transform<T>());
        }
        return vysledek;
    }

    friend std::ostream& operator<<(std::ostream& os, const Ucet& ucet);
};
