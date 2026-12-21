// Zaznam po 6 radcich: id, jmeno (s mezerou), vek, vyska, vaha, "a:b"
// g++ -std=c++20 -Wall -Wextra osoby.cpp -o osoby && ./osoby osoby_2026_02_24.txt
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct Osoba {
    int id;
    std::string jmeno;
    int vek;
    double vyska, vaha;
    double a, b;     // dvojice "5.5:9.9"
};

// precte jeden radek; false = konec souboru
bool Radek(std::istream& is, std::string& radek) {
    if (!std::getline(is, radek)) return false;
    if (!radek.empty() && radek.back() == '\r') radek.pop_back();
    return true;
}

std::vector<Osoba> Load(const std::string& cesta) {
    std::ifstream f(cesta);
    if (!f) throw std::runtime_error("soubor nelze otevrit");

    std::vector<Osoba> osoby;
    std::string id, jmeno, vek, vyska, vaha, dvojice;
    // 6 radku = 1 osoba; kdyz prvni chybi, je konec
    while (Radek(f, id)) {
        if (id.empty()) continue;
        if (!Radek(f, jmeno) || !Radek(f, vek) || !Radek(f, vyska) ||
            !Radek(f, vaha) || !Radek(f, dvojice)) {
            throw std::runtime_error("neuplny zaznam s id " + id);
        }
        Osoba o;
        o.id = std::stoi(id);
        o.jmeno = jmeno;                    // cely radek, i s mezerou
        o.vek = std::stoi(vek);
        o.vyska = std::stod(vyska);         // stod = string -> double
        o.vaha = std::stod(vaha);

        // "12:45.4" -> rozdelit podle ':'
        std::istringstream ss(dvojice);
        std::string a, b;
        if (!std::getline(ss, a, ':') || !std::getline(ss, b)) {
            throw std::runtime_error("spatna dvojice: " + dvojice);
        }
        o.a = std::stod(a);
        o.b = std::stod(b);
        osoby.push_back(o);
    }
    return osoby;
}

int main(int argc, char** argv) {
    if (argc != 2) { std::cerr << "Pouziti: " << argv[0] << " <soubor>\n"; return 1; }
    try {
        for (const Osoba& o : Load(argv[1])) {
            std::cout << o.id << " | " << o.jmeno << " | " << o.vek << " | " << o.vyska
                      << " | " << o.vaha << " | " << o.a << " : " << o.b << '\n';
        }
    } catch (const std::exception& ex) {
        std::cerr << "Chyba: " << ex.what() << '\n';
        return 1;
    }
}
