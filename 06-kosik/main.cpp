// KOSIK: nejmensi priklad karticky, krabice a sablony Filter
// Preklad: g++ -std=c++20 -Wall -Wextra main.cpp -o kosik && ./kosik

#include <iostream>
#include <string>
#include <vector>

// ===== KARTICKA =====
class Zbozi {
private:
    std::string mNazev;
    int mCena;

public:
    Zbozi(const std::string& nazev, int cena) : mNazev(nazev), mCena(cena) {}

    const std::string& Get_Nazev() const { return mNazev; }
    int Get_Cena() const { return mCena; }

    friend std::ostream& operator<<(std::ostream& os, const Zbozi& z) {
        return os << z.mNazev << ": " << z.mCena << " Kc";
    }
};

// ===== PODMINKY pro Filter: otazka ano / ne =====
struct Levne {
    bool Plati(const Zbozi& z) const { return z.Get_Cena() < 30; }
};

struct Drahe {
    bool Plati(const Zbozi& z) const { return z.Get_Cena() >= 100; }
};

struct DlouhyNazev {
    bool Plati(const Zbozi& z) const { return z.Get_Nazev().size() >= 5; }
};

// ===== KRABICE =====
class Kosik {
private:
    std::vector<Zbozi> mZbozi;

public:
    void Pridej(const Zbozi& z) { mZbozi.push_back(z); }

    // Jedna metoda misto Jen_Levne, Jen_Drahe, ...
    // T je podminka, dosadi se pri volani: Filter<Levne>()
    template<typename T>
    Kosik Filter() const {
        T podminka;
        Kosik vysledek;
        for (const Zbozi& z : mZbozi) {
            if (podminka.Plati(z)) {
                vysledek.Pridej(z);
            }
        }
        return vysledek;
    }

    friend std::ostream& operator<<(std::ostream& os, const Kosik& k) {
        for (const Zbozi& z : k.mZbozi) {
            os << z << '\n';
        }
        return os;
    }
};

int main() {
    Kosik kosik;
    kosik.Pridej(Zbozi{ "Rohlik", 3 });
    kosik.Pridej(Zbozi{ "Syr", 45 });
    kosik.Pridej(Zbozi{ "Maso", 120 });
    kosik.Pridej(Zbozi{ "Mleko", 22 });

    std::cout << "Vse:\n" << kosik;
    std::cout << "\nLevne:\n" << kosik.Filter<Levne>();          // Rohlik, Mleko
    std::cout << "\nDrahe:\n" << kosik.Filter<Drahe>();          // Maso
    std::cout << "\nDlouhy nazev:\n" << kosik.Filter<DlouhyNazev>();  // Rohlik, Mleko
    return 0;
}
