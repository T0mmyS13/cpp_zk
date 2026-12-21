#pragma once

#include <cstddef>
#include <filesystem>
#include <fstream>
#include <map>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "zaznam.h"

// Pomocna funkce: text "CHYBA" -> Zaznam::Uroven::CHYBA
// inline = funkce mimo tridu v hlavicce
inline Zaznam::Uroven Parse_Uroven(const std::string& text) {
    if (text == "INFO") return Zaznam::Uroven::INFO;
    if (text == "VAROVANI") return Zaznam::Uroven::VAROVANI;
    if (text == "CHYBA") return Zaznam::Uroven::CHYBA;
    throw std::runtime_error("neznama uroven: " + text);
}

// DENIK = seznam zaznamu + operace nad celym seznamem
class Denik {
    private:
        std::vector<Zaznam> mZaznamy;

    public:
        // Nacte denik ze souboru, pri chybe vyhodi vyjimku.
        void Load(const std::filesystem::path& cesta) {
            // 1. Overit cestu. throw funkci hned ukonci a chybu chyti main.
            if (!std::filesystem::exists(cesta)) {
                throw std::runtime_error("soubor neexistuje: " + cesta.string());
            }
            if (std::filesystem::is_directory(cesta)) {
                throw std::runtime_error("cesta je adresar: " + cesta.string());
            }

            // 2. Otevrit soubor. Zavre se sam na konci funkce.
            std::ifstream soubor{ cesta };
            if (!soubor) {
                throw std::runtime_error("soubor nelze otevrit: " + cesta.string());
            }

            // 3. Cist radek po radku.
            std::string radek;
            std::size_t cislo_radku = 0;
            while (std::getline(soubor, radek)) {
                cislo_radku++;                                 // pocitaji se i prazdne radky
                if (!radek.empty() && radek.back() == '\r') {  // konce radku z Windows
                    radek.pop_back();
                }
                if (radek.empty()) {
                    continue;                                  // preskocit prazdny radek
                }

                try {
                    // 4. Rozdelit podle stredniku: 2x po ';', potreti zbytek radku.
                    std::istringstream iss{ radek };
                    std::string uroven, modul, zprava;
                    if (!std::getline(iss, uroven, ';') ||
                        !std::getline(iss, modul, ';') ||
                        !std::getline(iss, zprava)) {
                        throw std::runtime_error("chybi cast zaznamu");
                    }
                    // 5. Vytvorit zaznam primo ve vectoru.
                    mZaznamy.emplace_back(Parse_Uroven(uroven), modul, zprava);
                } catch (const std::runtime_error& ex) {
                    // doplnit cislo radku a poslat chybu dal
                    throw std::runtime_error("radek " + std::to_string(cislo_radku) + ": " + ex.what());
                }
            }
        }

        // Posledni zaznam. & = jde ho zvenku zmenit: denik.Get_Posledni() += "...";
        Zaznam& Get_Posledni() {
            if (mZaznamy.empty()) {
                throw std::runtime_error("denik je prazdny");
            }
            return mZaznamy.back();
        }

        std::size_t Get_Pocet() const { return mZaznamy.size(); }

        // Pocet zaznamu s danou urovni (pretizeni: stejne jmeno, jiny parametr).
        std::size_t Get_Pocet(Zaznam::Uroven uroven) const {
            std::size_t pocet = 0;
            for (const Zaznam& zaznam : mZaznamy) {
                if (zaznam.Get_Uroven() == uroven) {
                    pocet++;
                }
            }
            return pocet;
        }

        // Pocty podle modulu: klic = jmeno modulu, hodnota = pocet.
        // std::map je serazena podle klice, abecedni poradi je zadarmo.
        std::map<std::string, std::size_t> Get_Pocty_Modulu() const {
            std::map<std::string, std::size_t> pocty;
            for (const Zaznam& zaznam : mZaznamy) {
                pocty[zaznam.Get_Modul()]++;   // chybejici klic [] vytvori s nulou
            }
            return pocty;
        }

        // Vrati NOVY denik jen se zaznamy, ktere podminka T pusti.
        // Pouziti: denik.Filter<JenChyby>()
        template<typename T>
        Denik Filter() const {
            const T podminka{};
            Denik vysledek;
            for (const Zaznam& zaznam : mZaznamy) {
                if (podminka(zaznam)) {
                    vysledek.mZaznamy.push_back(zaznam);
                }
            }
            return vysledek;
        }

        friend std::ostream& operator<<(std::ostream& os, const Denik& denik) {
            for (const Zaznam& zaznam : denik.mZaznamy) {
                os << zaznam << '\n';
            }
            return os;
        }
};
