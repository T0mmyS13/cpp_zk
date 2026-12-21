#pragma once

#include <cstddef>
#include <filesystem>
#include <map>
#include <ostream>
#include <string>
#include <vector>

#include "zaznam.h"

// DENIK = seznam zaznamu + operace nad celym seznamem
class Denik {
    private:
        std::vector<Zaznam> mZaznamy;

    public:
        // Nacte denik ze souboru, pri chybe vyhodi vyjimku.
        void Load(const std::filesystem::path& cesta);

        // Posledni zaznam. Vraci & (referenci), aby sel zvenku zmenit:
        // denik.Get_Posledni() += " (konec)";
        Zaznam& Get_Posledni();

        // Pocet vsech zaznamu.
        std::size_t Get_Pocet() const { return mZaznamy.size(); }

        // Pocet zaznamu s danou urovni. Stejne jmeno, jiny parametr = pretizeni.
        std::size_t Get_Pocet(Zaznam::Uroven uroven) const;

        // Pocty podle modulu: klic = jmeno modulu, hodnota = pocet.
        // std::map je serazena podle klice, abecedni poradi je tedy zadarmo.
        std::map<std::string, std::size_t> Get_Pocty_Modulu() const;

        // Vrati NOVY denik jen se zaznamy, ktere podminka T pusti.
        // Pouziti: denik.Filter<JenChyby>()
        // T je trida s operatorem (), ktery vezme zaznam a vrati true/false.
        // Sablona musi byt cela v .h, jinak se program neslinkuje.
        template<typename T>
        Denik Filter() const {
            const T podminka{};                    // vytvorit objekt podminky
            Denik vysledek;                        // zatim prazdny denik
            for (const Zaznam& zaznam : mZaznamy) {
                if (podminka(zaznam)) {            // zeptat se: vyhovuje?
                    vysledek.mZaznamy.push_back(zaznam);
                }
            }
            return vysledek;
        }

        // std::cout << denik
        friend std::ostream& operator<<(std::ostream& os, const Denik& denik);
};
