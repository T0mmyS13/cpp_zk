#pragma once

#include "Osoba.h"

// ===== podminky pro Filter (metoda Plati) =====
struct Dospely {
    bool Plati(const Osoba& o) const { return o.getVek() >= 18; }
};

struct Nadvaha {                 // BMI nad 25
    bool Plati(const Osoba& o) const { return o.getBMI() > 25.0; }
};

// ===== prevodniky pro Transform (metoda Zmen) =====
struct VelkaPismena {
    char Zmen(char c) const {
        if (c >= 'a' && c <= 'z') return c - 'a' + 'A';
        return c;
    }
};
