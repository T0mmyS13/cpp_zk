// UKOLNIK: reseni kroku 1 az 6
// Preklad:  g++ -std=c++20 -Wall -Wextra ukolnik_reseni.cpp -o ukolnik
// Spusteni: ./ukolnik   (ve slozce musi byt ukoly.txt)

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

// KROK 1
enum class Stav { Ceka, Hotovo };

class Ukol {
    private:
        Stav mStav;
        std::string mNazev;

    public:
        Ukol(Stav stav, const std::string& nazev) : mStav{ stav }, mNazev{ nazev } {}

        Stav Get_Stav() const { return mStav; }
        const std::string& Get_Nazev() const { return mNazev; }

        // KROK 2: volna funkce, vlevo je proud
        friend std::ostream& operator<<(std::ostream& os, const Ukol& ukol) {
            if (ukol.mStav == Stav::Ceka) {
                os << "[CEKA] ";
            } else {
                os << "[HOTOVO] ";
            }
            os << ukol.mNazev;
            return os;
        }

        // KROK 3: metoda, vlevo je Ukol
        Ukol& operator+=(const std::string& text) {
            mNazev += text;
            return *this;
        }
};

class Ukolnik {
    private:
        std::vector<Ukol> mUkoly;

    public:
        // KROK 4
        void Pridej(const Ukol& ukol) { mUkoly.push_back(ukol); }

        friend std::ostream& operator<<(std::ostream& os, const Ukolnik& ukolnik) {
            for (const Ukol& ukol : ukolnik.mUkoly) {
                os << ukol << '\n';
            }
            return os;
        }

        // KROK 5
        int Get_Pocet(Stav stav) const {
            int pocet = 0;
            for (const Ukol& ukol : mUkoly) {
                if (ukol.Get_Stav() == stav) {
                    pocet++;
                }
            }
            return pocet;
        }

        // KROK 6
        void Load(const std::string& cesta) {
            if (!std::filesystem::exists(cesta)) {
                throw std::runtime_error("soubor neexistuje: " + cesta);
            }
            std::ifstream soubor{ cesta };
            if (!soubor) {
                throw std::runtime_error("soubor nelze otevrit: " + cesta);
            }

            std::string radek;
            while (std::getline(soubor, radek)) {
                if (radek.empty()) {
                    continue;                       // prazdny radek preskocit
                }

                std::istringstream iss{ radek };
                std::string stav, nazev;
                std::getline(iss, stav, ';');       // po strednik
                std::getline(iss, nazev);           // zbytek radku

                if (stav == "CEKA") {
                    Pridej(Ukol{ Stav::Ceka, nazev });
                } else if (stav == "HOTOVO") {
                    Pridej(Ukol{ Stav::Hotovo, nazev });
                } else {
                    throw std::runtime_error("neznamy stav: " + stav);
                }
            }
        }
};

int main() {
    try {
        Ukol ukol{ Stav::Ceka, "Uklidit" };
        ukol += " pokoj";

        Ukolnik rucne;
        rucne.Pridej(ukol);
        rucne.Pridej(Ukol{ Stav::Hotovo, "Nakoupit" });
        std::cout << rucne;
        std::cout << "Hotovo: " << rucne.Get_Pocet(Stav::Hotovo) << '\n';

        Ukolnik ze_souboru;
        ze_souboru.Load("ukoly.txt");
        std::cout << "Ze souboru:\n" << ze_souboru;
        std::cout << "Ceka: " << ze_souboru.Get_Pocet(Stav::Ceka) << '\n';
    } catch (const std::exception& ex) {
        std::cerr << "Chyba: " << ex.what() << '\n';
        return 1;
    }
    return 0;
}
