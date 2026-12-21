#pragma once

#include <cstddef>
#include <filesystem>
#include <fstream>
#include <memory>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Polozky.h"

// KRABICE: seznam ukazatelu na predka; uvnitr muze byt Cislo, Text i Bod
class Seznam {
private:
    // vector<Polozka> nejde: potomci by se "urizli" na predka.
    // unique_ptr = ukazatel, ktery objekt sam smaze (zadne delete).
    std::vector<std::unique_ptr<Polozka>> _polozky;

public:
    // unique_ptr kopirovat nejde, proto Seznam jen presouvat
    Seznam() = default;
    Seznam(const Seznam&) = delete;
    Seznam& operator=(const Seznam&) = delete;
    Seznam(Seznam&&) noexcept = default;
    Seznam& operator=(Seznam&&) noexcept = default;
    ~Seznam() = default;

    void Load(const std::filesystem::path& cesta) {
        if (!std::filesystem::exists(cesta)) throw std::runtime_error("soubor neexistuje");
        if (std::filesystem::is_directory(cesta)) throw std::runtime_error("cesta je adresar");
        std::ifstream f(cesta);
        if (!f) throw std::runtime_error("soubor nelze otevrit");

        std::string radek;
        int cislo = 0;
        while (std::getline(f, radek)) {
            cislo++;
            if (!radek.empty() && radek.back() == '\r') radek.pop_back();
            if (radek.empty()) continue;

            std::istringstream ss(radek);
            std::string typ;
            ss >> typ;                                    // prvni slovo = znacka
            const std::string kde = "radek " + std::to_string(cislo) + ": ";

            if (typ == "in") {
                int h;
                if (!(ss >> h)) throw std::runtime_error(kde + "cekam cislo");
                _polozky.push_back(std::make_unique<Cislo>(h));
            } else if (typ == "st") {
                std::string text;
                std::getline(ss >> std::ws, text);        // ws = preskoc mezeru, pak zbytek
                if (text.empty()) throw std::runtime_error(kde + "chybi text");
                _polozky.push_back(std::make_unique<Text>(text));
            } else if (typ == "pt") {
                int x, y;
                if (!(ss >> x >> y)) throw std::runtime_error(kde + "cekam 2 cisla");
                _polozky.push_back(std::make_unique<Bod>(x, y));
            } else {
                throw std::runtime_error(kde + "neznamy typ " + typ);
            }
        }
    }

    std::size_t Get_Pocet() const { return _polozky.size(); }

    std::size_t Get_Pocet(Druh druh) const {
        std::size_t n = 0;
        for (const auto& p : _polozky) {
            if (p->Get_Druh() == druh) n++;
        }
        return n;
    }

    // soucet cisel; Text a Bod vrati 0 (vychozi verze z predka)
    long long Get_Soucet_Cisel() const {
        long long soucet = 0;
        for (const auto& p : _polozky) soucet += p->Get_Cislo();
        return soucet;
    }

    // vsechny texty za sebou do jedne vety
    std::string Get_Veta() const {
        std::string veta;
        for (const auto& p : _polozky) {
            const std::string t = p->Get_Text();
            if (t.empty()) continue;                      // neni to Text
            if (!veta.empty()) veta += ", ";
            veta += t;
        }
        return veta;
    }

    // soucet vsech bodu; tady potrebujeme skutecny Bod -> dynamic_cast
    Bod Get_Soucet_Bodu() const {
        Bod soucet(0, 0);
        for (const auto& p : _polozky) {
            // dynamic_cast vrati nullptr, kdyz polozka neni Bod
            if (const Bod* b = dynamic_cast<const Bod*>(p.get())) {
                soucet = soucet + *b;
            }
        }
        return soucet;
    }

    friend std::ostream& operator<<(std::ostream& os, const Seznam& s) {
        for (const auto& p : s._polozky) os << *p << '\n';   // *p = polozka, << zavola virtualni Vypis
        return os;
    }
};
