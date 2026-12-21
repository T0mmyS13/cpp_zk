#pragma once

#include <ostream>
#include <string>

// ZAZNAM = jeden radek deniku, napr. "CHYBA;server;Disk je plny"
// V .h je napsane, CO trida umi. Jak to dela, je v zaznam.cpp.
class Zaznam {
    public:
        // Vycet: uroven muze byt jen jedna z techto tri hodnot.
        // Zvenku se pise Zaznam::Uroven::CHYBA.
        enum class Uroven {
            INFO,
            VAROVANI,
            CHYBA
        };

    private:
        // Data zaznamu. Private = zvenku na ne nejde sahnout primo.
        Uroven mUroven;
        std::string mModul;
        std::string mZprava;

    public:
        // Konstruktor: vytvori zaznam a naplni vsechny tri cleny.
        Zaznam(Uroven uroven, const std::string& modul, const std::string& zprava);

        // Copy a move semantika. "= default" = prekladac to udela sam, clen po clenu.
        Zaznam(const Zaznam& other) = default;                 // Zaznam b = a;
        Zaznam(Zaznam&& other) noexcept = default;             // Zaznam b = std::move(a);
        Zaznam& operator=(const Zaznam& other) = default;      // b = a;
        Zaznam& operator=(Zaznam&& other) noexcept = default;  // b = std::move(a);
        ~Zaznam() = default;                                   // zanik objektu

        // Gettery: cteni soukromych dat zvenku.
        // const na konci = metoda objekt nemeni.
        // Text se vraci pres const & = bez kopirovani.
        Uroven Get_Uroven() const { return mUroven; }
        const std::string& Get_Modul() const { return mModul; }
        const std::string& Get_Zprava() const { return mZprava; }

        // zaznam += "text"
        // METODA: vlevo od += stoji Zaznam, takze staci jeden parametr (to vpravo).
        Zaznam& operator+=(const std::string& text);

        // std::cout << zaznam
        // NENI metoda: vlevo od << stoji proud, proto dva parametry.
        // friend = tahle funkce smi na soukrome cleny.
        friend std::ostream& operator<<(std::ostream& os, const Zaznam& zaznam);
};

// Vypis samotne urovne jako textu (enum class se sam vypsat neumi).
std::ostream& operator<<(std::ostream& os, Zaznam::Uroven uroven);
