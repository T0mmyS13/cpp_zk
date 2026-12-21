#pragma once   // hlavicka se vlozi jen jednou, i kdyz ji chce vic souboru

#include <ostream>
#include <string>

enum class TypTransakce {
    VKLAD,
    VYBER,
    POPLATEK
};

// KARTICKA: jedna transakce
class Transakce {
private:
    TypTransakce _type;
    unsigned int _price;
    std::string _desc;

public:
    Transakce(TypTransakce type, unsigned int price, const std::string& desc);

    // Uplna copy a move semantika. Vzdy vsech pet radku:
    // kdyz napises jen nektere, prekladac ostatni muze vynechat.
    Transakce(const Transakce& other) = default;
    Transakce(Transakce&& other) noexcept = default;
    Transakce& operator=(const Transakce& other) = default;
    Transakce& operator=(Transakce&& other) noexcept = default;
    ~Transakce() = default;

    TypTransakce getType() const { return _type; }
    unsigned int getPrice() const { return _price; }
    const std::string& getDesc() const { return _desc; }

    // pripoji text na konec popisu
    Transakce& operator+=(const std::string& text);

    // Vrati NOVOU transakci s prevedenou castkou.
    // T je trida, ktera ma metodu Zmen (viz Transformace.h).
    // Sablona musi byt cela v .h souboru.
    template<typename T>
    Transakce Transform() const {
        T prevodnik;                                  // 1. vyrob prevodnik
        unsigned int nova = prevodnik.Zmen(_price);   // 2. nech ho zmenit castku
        return Transakce(_type, nova, _desc);         // 3. vrat novou transakci
    }

    friend std::ostream& operator<<(std::ostream& os, const Transakce& t);
};
