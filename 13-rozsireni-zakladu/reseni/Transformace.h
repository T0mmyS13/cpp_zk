#pragma once

// NOVE: prevodniky ceny pro Transform / TransformAll
struct Sleva10 {
    double Zmen(double cena) const { return cena * 0.9; }
};

struct Zdrazeni20 {
    double Zmen(double cena) const { return cena * 1.2; }
};
