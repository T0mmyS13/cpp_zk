// SLOVA (format ze zkousky 27. 1. 2023): jedno slovo na radek
// g++ -std=c++20 -Wall -Wextra main.cpp -o slova && ./slova slova.txt

#include <algorithm>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

// ===== PREVODNIKY pro TransformAll =====
struct VelkaPismena {
    char Zmen(char c) const {
        if (c >= 'a' && c <= 'z') return c - 'a' + 'A';
        return c;
    }
};

struct PosunAbecedy {                    // a->b, z->a
    char Zmen(char c) const {
        if (c >= 'a' && c <= 'z') return 'a' + (c - 'a' + 1) % 26;
        return c;
    }
};

class Slova {
private:
    std::vector<std::string> _slova;

public:
    void Load(const std::filesystem::path& cesta) {
        if (!std::filesystem::exists(cesta)) throw std::runtime_error("soubor neexistuje");
        if (std::filesystem::is_directory(cesta)) throw std::runtime_error("cesta je adresar");
        std::ifstream f(cesta);
        if (!f) throw std::runtime_error("soubor nelze otevrit");

        std::string slovo;
        while (f >> slovo) {             // >> preskoci mezery, konce radku i \r
            _slova.push_back(slovo);
        }
        if (_slova.empty()) throw std::runtime_error("soubor je prazdny");
    }

    std::size_t Pocet() const { return _slova.size(); }

    // kazde n-te slovo od zacatku, spojene mezerou
    std::string Kazde(std::size_t n) const {
        std::string vysledek;
        for (std::size_t i = 0; i < _slova.size(); i += n) {
            if (!vysledek.empty()) vysledek += ' ';
            vysledek += _slova[i];
        }
        return vysledek;
    }

    // nejdelsi slovo: max_element s lambdou "je a kratsi nez b?"
    const std::string& Nejdelsi() const {
        return *std::max_element(_slova.begin(), _slova.end(),
            [](const std::string& a, const std::string& b) { return a.size() < b.size(); });
    }

    // serazena kopie bez duplicit
    Slova Unikatni() const {
        Slova kopie = *this;
        std::sort(kopie._slova.begin(), kopie._slova.end());
        // unique presune duplicity na konec, erase je smaze
        kopie._slova.erase(std::unique(kopie._slova.begin(), kopie._slova.end()), kopie._slova.end());
        return kopie;
    }

    // kolik slov ma kterou delku; mapa je serazena podle klice
    std::map<std::size_t, std::size_t> Pocty_Podle_Delky() const {
        std::map<std::size_t, std::size_t> pocty;
        for (const std::string& s : _slova) pocty[s.size()]++;
        return pocty;
    }

    // kolikrat se slovo opakuje
    std::size_t Vyskyty(const std::string& hledane) const {
        return std::count(_slova.begin(), _slova.end(), hledane);
    }

    template<typename T>
    Slova TransformAll() const {
        T prevodnik;
        Slova vysledek = *this;
        for (std::string& s : vysledek._slova) {
            for (char& c : s) c = prevodnik.Zmen(c);
        }
        return vysledek;
    }

    friend std::ostream& operator<<(std::ostream& os, const Slova& s) {
        for (const std::string& slovo : s._slova) os << slovo << ' ';
        return os;
    }
};

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Pouziti: " << argv[0] << " <soubor>\n";
        return 1;
    }

    try {
        Slova slova;
        slova.Load(argv[1]);

        std::cout << "Pocet: " << slova.Pocet() << '\n';
        std::cout << "Kazde treti: " << slova.Kazde(3) << '\n';
        std::cout << "Nejdelsi: " << slova.Nejdelsi() << '\n';
        std::cout << "'never' se opakuje: " << slova.Vyskyty("never") << "x\n";

        std::cout << "\nPodle delky:\n";
        for (const auto& [delka, pocet] : slova.Pocty_Podle_Delky()) {
            std::cout << "  " << delka << " znaku: " << pocet << '\n';
        }

        std::cout << "\nUnikatni: " << slova.Unikatni() << '\n';
        std::cout << "Velkymi:  " << slova.TransformAll<VelkaPismena>() << '\n';
        std::cout << "Posun:    " << slova.TransformAll<PosunAbecedy>() << '\n';
    } catch (const std::exception& ex) {
        std::cerr << "Chyba: " << ex.what() << '\n';
        return 1;
    }
    return 0;
}
