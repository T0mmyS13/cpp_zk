// CISLA (format ze zkousky 10. 2. 2023): jedno desetinne cislo na radek
// g++ -std=c++20 -Wall -Wextra main.cpp -o cisla && ./cisla cisla.txt

#include <algorithm>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <vector>

// ===== PREVODNIKY pro TransformAll =====
struct Dvojnasobek {
    double Zmen(double x) const { return x * 2; }
};

struct NaCele {                          // zaokrouhli na cele cislo
    double Zmen(double x) const { return static_cast<long>(x + 0.5); }
};

class Rada {
private:
    std::vector<double> _cisla;

public:
    void Load(const std::filesystem::path& cesta) {
        if (!std::filesystem::exists(cesta)) throw std::runtime_error("soubor neexistuje");
        if (std::filesystem::is_directory(cesta)) throw std::runtime_error("cesta je adresar");
        std::ifstream f(cesta);
        if (!f) throw std::runtime_error("soubor nelze otevrit");

        double x;
        while (f >> x) {                 // >> preskoci konce radku i \r
            _cisla.push_back(x);
        }
        if (!f.eof()) {                  // cyklus skoncil drive nez na konci = nesmysl v souboru
            throw std::runtime_error("neplatne cislo za " + std::to_string(_cisla.size()) + ". hodnotou");
        }
        if (_cisla.empty()) throw std::runtime_error("soubor je prazdny");
    }

    std::size_t Pocet() const { return _cisla.size(); }

    double Soucet() const {
        return std::accumulate(_cisla.begin(), _cisla.end(), 0.0);   // 0.0, ne 0!
    }

    double Prumer() const { return Soucet() / _cisla.size(); }

    double Min() const { return *std::min_element(_cisla.begin(), _cisla.end()); }
    double Max() const { return *std::max_element(_cisla.begin(), _cisla.end()); }

    // kolik cisel je nad hranici; [hranice] = lambda si ji vezme zvenku
    std::size_t Pocet_Nad(double hranice) const {
        return std::count_if(_cisla.begin(), _cisla.end(),
                             [hranice](double x) { return x > hranice; });
    }

    // vrati serazenou KOPII, puvodni poradi zustane
    Rada Serazena() const {
        Rada kopie = *this;
        std::sort(kopie._cisla.begin(), kopie._cisla.end());
        return kopie;
    }

    template<typename T>
    Rada TransformAll() const {
        T prevodnik;
        Rada vysledek;
        for (double x : _cisla) vysledek._cisla.push_back(prevodnik.Zmen(x));
        return vysledek;
    }

    // vypise prvnich n cisel na jeden radek
    void Vypis(std::ostream& os, std::size_t n) const {
        for (std::size_t i = 0; i < n && i < _cisla.size(); i++) os << _cisla[i] << ' ';
        os << '\n';
    }
};

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Pouziti: " << argv[0] << " <soubor>\n";
        return 1;
    }

    try {
        Rada rada;
        rada.Load(argv[1]);

        std::cout << "Pocet: " << rada.Pocet() << '\n'
                  << "Prumer: " << rada.Prumer() << '\n'
                  << "Min: " << rada.Min() << '\n'
                  << "Max: " << rada.Max() << '\n'
                  << "Nad 10: " << rada.Pocet_Nad(10) << '\n';

        std::cout << "\nPrvnich 5:           ";
        rada.Vypis(std::cout, 5);
        std::cout << "Serazene, prvnich 5: ";
        rada.Serazena().Vypis(std::cout, 5);
        std::cout << "Dvojnasobek:         ";
        rada.TransformAll<Dvojnasobek>().Vypis(std::cout, 5);
        std::cout << "Na cele:             ";
        rada.TransformAll<NaCele>().Vypis(std::cout, 5);
    } catch (const std::exception& ex) {
        std::cerr << "Chyba: " << ex.what() << '\n';
        return 1;
    }
    return 0;
}
