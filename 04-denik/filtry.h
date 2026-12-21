#pragma once

#include <cstddef>

#include "zaznam.h"

// Podminky pro Denik::Filter.
// Trida s operatorem () je FUNKTOR: jeji objekt jde zavolat jako funkci.

// Pusti jen chyby.
struct JenChyby {
    bool operator()(const Zaznam& zaznam) const {
        return zaznam.Get_Uroven() == Zaznam::Uroven::CHYBA;
    }
};

// Pusti zpravy dlouhe aspon N znaku.
// N je cislo zadane pri prekladu: MinDelka<10>
template<std::size_t N>
struct MinDelka {
    bool operator()(const Zaznam& zaznam) const {
        return zaznam.Get_Zprava().size() >= N;
    }
};
