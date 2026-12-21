// Kazdy radek zacina znackou typu:  in <cislo>   st <text>   pt <x> <y>
// Typicka zkouskova uloha na dedicnost (predek + 3 potomci).
// g++ -std=c++20 -Wall -Wextra prikazy.cpp -o prikazy && ./prikazy prikazy_2026_01_08.txt
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

class Polozka {
public:
    virtual ~Polozka() = default;
    virtual void Vypis(std::ostream& os) const = 0;
};

class Cislo : public Polozka {
    int mHodnota;
public:
    explicit Cislo(int h) : mHodnota(h) {}
    void Vypis(std::ostream& os) const override { os << "cislo " << mHodnota; }
};

class Text : public Polozka {
    std::string mText;
public:
    explicit Text(const std::string& t) : mText(t) {}
    void Vypis(std::ostream& os) const override { os << "text \"" << mText << '"'; }
};

class Bod : public Polozka {
    int mX, mY;
public:
    Bod(int x, int y) : mX(x), mY(y) {}
    void Vypis(std::ostream& os) const override { os << "bod [" << mX << ", " << mY << ']'; }
};

std::vector<std::unique_ptr<Polozka>> Load(const std::string& cesta) {
    std::ifstream f(cesta);
    if (!f) throw std::runtime_error("soubor nelze otevrit");

    std::vector<std::unique_ptr<Polozka>> polozky;
    std::string radek;
    int cislo = 0;
    while (std::getline(f, radek)) {
        cislo++;
        if (!radek.empty() && radek.back() == '\r') radek.pop_back();
        if (radek.empty()) continue;

        std::istringstream ss(radek);
        std::string typ;
        ss >> typ;                                   // prvni slovo = znacka

        if (typ == "in") {
            int h;
            if (!(ss >> h)) throw std::runtime_error("radek " + std::to_string(cislo) + ": cekam cislo");
            polozky.push_back(std::make_unique<Cislo>(h));
        } else if (typ == "st") {
            std::string text;
            std::getline(ss >> std::ws, text);       // ws = preskoc mezeru, pak zbytek radku
            polozky.push_back(std::make_unique<Text>(text));
        } else if (typ == "pt") {
            int x, y;
            if (!(ss >> x >> y)) throw std::runtime_error("radek " + std::to_string(cislo) + ": cekam 2 cisla");
            polozky.push_back(std::make_unique<Bod>(x, y));
        } else {
            throw std::runtime_error("radek " + std::to_string(cislo) + ": neznamy typ " + typ);
        }
    }
    return polozky;
}

int main(int argc, char** argv) {
    if (argc != 2) { std::cerr << "Pouziti: " << argv[0] << " <soubor>\n"; return 1; }
    try {
        for (const auto& p : Load(argv[1])) {
            p->Vypis(std::cout);
            std::cout << '\n';
        }
    } catch (const std::exception& ex) {
        std::cerr << "Chyba: " << ex.what() << '\n';
        return 1;
    }
}
