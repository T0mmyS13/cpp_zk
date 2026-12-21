#pragma once

#include <ostream>
#include <string>

// ZAZNAM = jeden radek deniku, napr. "CHYBA;server;Disk je plny"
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
        // Konstruktor: cast za dvojteckou nastavi cleny rovnou pri vzniku.
        Zaznam(Uroven uroven, const std::string& modul, const std::string& zprava)
            : mUroven{ uroven }, mModul{ modul }, mZprava{ zprava } {}

        // Copy a move semantika. "= default" = prekladac to udela sam.
        Zaznam(const Zaznam& other) = default;                 // Zaznam b = a;
        Zaznam(Zaznam&& other) noexcept = default;             // Zaznam b = std::move(a);
        Zaznam& operator=(const Zaznam& other) = default;      // b = a;
        Zaznam& operator=(Zaznam&& other) noexcept = default;  // b = std::move(a);
        ~Zaznam() = default;

        // Gettery. const na konci = metoda objekt nemeni.
        Uroven Get_Uroven() const { return mUroven; }
        const std::string& Get_Modul() const { return mModul; }
        const std::string& Get_Zprava() const { return mZprava; }

        // zaznam += "text"   METODA: vlevo od += stoji Zaznam
        Zaznam& operator+=(const std::string& text) {
            mZprava += text;
            return *this;
        }

        // std::cout << zaznam   vypise: [CHYBA] server: Disk je plny
        // friend volna funkce: vlevo od << stoji proud
        friend std::ostream& operator<<(std::ostream& os, const Zaznam& zaznam) {
            os << '[';
            switch (zaznam.mUroven) {
                case Uroven::INFO:     os << "INFO"; break;
                case Uroven::VAROVANI: os << "VAROVANI"; break;
                case Uroven::CHYBA:    os << "CHYBA"; break;
            }
            os << "] " << zaznam.mModul << ": " << zaznam.mZprava;
            return os;
        }
};
