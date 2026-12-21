#include "Transakce.h"

Transakce::Transakce(TypTransakce type, unsigned int price, const std::string& desc)
    : _type(type), _price(price), _desc(desc) {
}

Transakce& Transakce::operator+=(const std::string& text) {
    _desc += text;
    return *this;
}

// vypise napr.: VYBER 830 Nakup potravin
std::ostream& operator<<(std::ostream& os, const Transakce& t) {
    switch (t._type) {
        case TypTransakce::VKLAD:
            os << "VKLAD";
            break;
        case TypTransakce::VYBER:
            os << "VYBER";
            break;
        case TypTransakce::POPLATEK:
            os << "POPLATEK";
            break;
    }
    os << " " << t._price << " " << t._desc;
    return os;
}
