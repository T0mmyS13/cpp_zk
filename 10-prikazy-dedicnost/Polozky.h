#pragma once

#include <memory>
#include <ostream>
#include <string>

// Druh polozky: abychom umeli pocitat, kolik je ceho
enum class Druh { CISLO, TEXT, BOD };

// ===== PREDEK =====
// Spolecny "tvar" vsech polozek. Sam o sobe vytvorit nejde (= 0).
class Polozka {
public:
    // virtual destruktor: mazeme pres ukazatel na predka
    virtual ~Polozka() = default;

    // = 0: kazdy potomek MUSI napsat svou verzi
    virtual Druh Get_Druh() const = 0;
    virtual void Vypis(std::ostream& os) const = 0;

    // bez = 0: vychozi verze, potomek ji prepsat MUZE
    virtual int Get_Cislo() const { return 0; }
    virtual std::string Get_Text() const { return ""; }

    // << staci jeden pro vsechny: zavola virtualni Vypis
    friend std::ostream& operator<<(std::ostream& os, const Polozka& p) {
        p.Vypis(os);
        return os;
    }
};

// ===== POTOMCI =====
class Cislo : public Polozka {
private:
    int _hodnota;

public:
    explicit Cislo(int hodnota) : _hodnota(hodnota) {}

    Druh Get_Druh() const override { return Druh::CISLO; }
    int Get_Cislo() const override { return _hodnota; }
    void Vypis(std::ostream& os) const override { os << "in " << _hodnota; }
};

class Text : public Polozka {
private:
    std::string _text;

public:
    explicit Text(const std::string& text) : _text(text) {}

    Druh Get_Druh() const override { return Druh::TEXT; }
    std::string Get_Text() const override { return _text; }
    void Vypis(std::ostream& os) const override { os << "st \"" << _text << '"'; }
};

class Bod : public Polozka {
private:
    int _x, _y;

public:
    Bod(int x, int y) : _x(x), _y(y) {}

    int Get_X() const { return _x; }
    int Get_Y() const { return _y; }

    // soucet dvou bodu: [4,6] + [10,10] = [14,16]
    Bod operator+(const Bod& other) const { return Bod(_x + other._x, _y + other._y); }

    Druh Get_Druh() const override { return Druh::BOD; }
    void Vypis(std::ostream& os) const override { os << "pt [" << _x << ", " << _y << ']'; }
};
