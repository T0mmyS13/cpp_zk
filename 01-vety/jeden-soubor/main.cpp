// VZOROVE ZADANI: Veta a Text (cele v jednom souboru)
// Preklad:  g++ -std=c++20 -Wall -Wextra vety_reseni.cpp -o vety
// Spusteni: ./vety loremipsum.txt

#include <cstddef>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

// Silne typovany vycet: druh vety podle znamenka na konci
enum class Druh {
    Oznamovaci,   // .
    Tazaci,       // ?
    Neukoncena    // soubor skoncil bez znamenka
};

// ===== TRANSFORMACE: jeden znak dovnitr, jeden znak ven =====

// male pismeno -> velke, ostatni beze zmeny
struct UpperCaseTransformer {
    char operator()(char c) const {
        if (c >= 'a' && c <= 'z') {
            return static_cast<char>(c - 'a' + 'A');
        }
        return c;
    }
};

// posun v abecede o 1: a -> b, z -> a (zbytek po deleni 26 vrati z na zacatek)
struct AlphabetShiftTransformer {
    char operator()(char c) const {
        if (c >= 'a' && c <= 'z') {
            return static_cast<char>('a' + (c - 'a' + 1) % 26);
        }
        if (c >= 'A' && c <= 'Z') {
            return static_cast<char>('A' + (c - 'A' + 1) % 26);
        }
        return c;
    }
};

// ===== KARTICKA: jedna veta =====
class Veta {
    private:
        std::string mText;   // text BEZ znamenka na konci
        Druh mDruh;          // znamenko se pozna podle druhu

    public:
        Veta(const std::string& text, Druh druh) : mText{ text }, mDruh{ druh } {}

        // uplna copy a move semantika
        Veta(const Veta& other) = default;
        Veta(Veta&& other) noexcept = default;
        Veta& operator=(const Veta& other) = default;
        Veta& operator=(Veta&& other) noexcept = default;
        ~Veta() = default;

        Druh Get_Druh() const { return mDruh; }

        // pocet znaku i se znamenkem
        std::size_t Get_Pocet_Znaku() const {
            if (mDruh == Druh::Neukoncena) {
                return mText.size();
            }
            return mText.size() + 1;
        }

        // Prida slovo na konec. Znamenko v mText neni,
        // takze slovo je automaticky pred nim.
        Veta& operator+=(const std::string& slovo) {
            mText += " " + slovo;
            return *this;
        }

        // Vrati NOVOU vetu, kde kazdy znak prosel transformaci T.
        // Transform<UpperCaseTransformer>() -> T je UpperCaseTransformer
        template<typename T>
        Veta Transform() const {
            const T zmen{};              // objekt, ktery umi zmenit znak
            Veta vysledek{ *this };      // kopie teto vety
            for (char& c : vysledek.mText) {   // & = menim primo znaky v kopii
                c = zmen(c);
            }
            return vysledek;
        }

        friend std::ostream& operator<<(std::ostream& os, const Veta& veta) {
            os << veta.mText;
            if (veta.mDruh == Druh::Oznamovaci) {
                os << '.';
            } else if (veta.mDruh == Druh::Tazaci) {
                os << '?';
            }
            return os;
        }
};

// ===== KRABICE: seznam vet =====
class Text {
    private:
        std::vector<Veta> mVety;

        // Ulozi rozepsanou vetu a vyprazdni ji pro dalsi.
        void Uloz(std::string& rozepsana, Druh druh) {
            if (!rozepsana.empty()) {
                mVety.push_back(Veta{ rozepsana, druh });
                rozepsana.clear();
            }
        }

    public:
        void Load(const std::filesystem::path& cesta) {
            if (!std::filesystem::exists(cesta)) {
                throw std::runtime_error("vstupni soubor neexistuje");
            }
            if (std::filesystem::is_directory(cesta)) {
                throw std::runtime_error("vstupni cesta je adresarem");
            }
            std::ifstream soubor{ cesta };
            if (!soubor) {
                throw std::runtime_error("vstupni soubor nelze otevrit");
            }

            // Cteme po znacich, protoze veta muze byt pres vic radku.
            std::string rozepsana;
            char c;
            while (soubor.get(c)) {          // get cte i mezery, >> by je preskocil
                if (c == '.') {
                    Uloz(rozepsana, Druh::Oznamovaci);
                } else if (c == '?') {
                    Uloz(rozepsana, Druh::Tazaci);
                } else if (c == ' ' || c == '\n' || c == '\r') {
                    // mezera jen mezi slova: ne na zacatek vety a ne dvakrat
                    if (!rozepsana.empty() && rozepsana.back() != ' ') {
                        rozepsana += ' ';
                    }
                } else {
                    rozepsana += c;          // pismeno nebo carka
                }
            }

            // zbytek souboru bez znamenka; mezeru z konce radku zahodit
            if (!rozepsana.empty() && rozepsana.back() == ' ') {
                rozepsana.pop_back();
            }
            Uloz(rozepsana, Druh::Neukoncena);
        }

        // & = vraci primo posledni vetu v seznamu, ne kopii
        Veta& Get_Posledni() {
            if (mVety.empty()) {
                throw std::runtime_error("text neobsahuje zadnou vetu");
            }
            return mVety.back();
        }

        std::size_t Get_Pocet() const { return mVety.size(); }

        std::size_t Get_Pocet(Druh druh) const {
            std::size_t pocet = 0;
            for (const Veta& veta : mVety) {
                if (veta.Get_Druh() == druh) {
                    pocet++;
                }
            }
            return pocet;
        }

        std::size_t Get_Pocet_Znaku() const {
            std::size_t soucet = 0;
            for (const Veta& veta : mVety) {
                soucet += veta.Get_Pocet_Znaku();
            }
            return soucet;
        }

        // Na kazdou vetu zavola Transform<T> a vysledky da do noveho textu.
        template<typename T>
        Text TransformAll() const {
            Text vysledek;
            for (const Veta& veta : mVety) {
                vysledek.mVety.push_back(veta.Transform<T>());
            }
            return vysledek;
        }

        friend std::ostream& operator<<(std::ostream& os, const Text& text) {
            for (const Veta& veta : text.mVety) {
                os << veta << '\n';
            }
            return os;
        }
};

// ===== PROGRAM =====
int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Pouziti: " << argv[0] << " <soubor>\n";
        return 1;
    }

    try {
        Text input;
        input.Load(argv[1]);
        input.Get_Posledni() += "amen";

        std::cout << "Pocet vet: " << input.Get_Pocet() << '\n';
        std::cout << "Oznamovaci: " << input.Get_Pocet(Druh::Oznamovaci) << '\n';
        std::cout << "Tazaci: " << input.Get_Pocet(Druh::Tazaci) << '\n';
        std::cout << "Neukoncene: " << input.Get_Pocet(Druh::Neukoncena) << '\n';
        std::cout << "Pocet znaku: " << input.Get_Pocet_Znaku() << '\n';

        const Text velka = input.TransformAll<UpperCaseTransformer>();
        const Text posun = input.TransformAll<AlphabetShiftTransformer>();

        std::cout << "\nPuvodni:\n" << input;
        std::cout << "\nVelka pismena:\n" << velka;
        std::cout << "\nPosun o 1:\n" << posun;
    } catch (const std::exception& ex) {
        std::cerr << "Chyba pri nacitani: " << ex.what() << '\n';
        return 1;
    }
    return 0;
}
