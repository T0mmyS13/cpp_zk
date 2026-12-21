#pragma once   // hlavicka se vlozi jen jednou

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
    Transakce(TypTransakce type, unsigned int price, const std::string& desc)
        : _type(type), _price(price), _desc(desc) {}

    // Uplna copy a move semantika
    Transakce(const Transakce& other) = default;
    Transakce(Transakce&& other) noexcept = default;
    Transakce& operator=(const Transakce& other) = default;
    Transakce& operator=(Transakce&& other) noexcept = default;
    ~Transakce() = default;

    TypTransakce getType() const { return _type; }
    unsigned int getPrice() const { return _price; }
    const std::string& getDesc() const { return _desc; }

    // pripoji text na konec popisu
    Transakce& operator+=(const std::string& text) {
        _desc += text;
        return *this;
    }

    // Vrati NOVOU transakci s prevedenou castkou.
    // T je trida s metodou Zmen (viz Transformace.h).
    template<typename T>
    Transakce Transform() const {
        T prevodnik;                                  // 1. vyrob prevodnik
        unsigned int nova = prevodnik.Zmen(_price);   // 2. nech ho zmenit castku
        return Transakce(_type, nova, _desc);         // 3. vrat novou transakci
    }

    // vypise napr.: VYBER 830 Nakup potravin
    friend std::ostream& operator<<(std::ostream& os, const Transakce& t) {
        switch (t._type) {
            case TypTransakce::VKLAD:    os << "VKLAD"; break;
            case TypTransakce::VYBER:    os << "VYBER"; break;
            case TypTransakce::POPLATEK: os << "POPLATEK"; break;
        }
        os << " " << t._price << " " << t._desc;
        return os;
    }
};
