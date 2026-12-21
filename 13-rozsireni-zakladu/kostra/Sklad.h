#pragma once

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "config.h"

class Polozka {
public:
    std::string nazev;
    int pocet;
    int cena;

    Polozka(std::string n, int p, int c) {
        nazev = n;
        pocet = p;
        cena = c;
    }

    int Cena_S_DPH() {
        return cena + cena * DPH / 100;
    }
};

class Sklad {
private:
    std::vector<Polozka*> polozky;

public:
    void Load(std::string cesta) {
        std::ifstream f(cesta);
        std::string radek;
        while (std::getline(f, radek)) {
            std::istringstream ss(radek);
            std::string nazev, pocet, cena;
            std::getline(ss, nazev, ';');
            std::getline(ss, pocet, ';');
            std::getline(ss, cena, ';');
            polozky.push_back(new Polozka(nazev, std::stoi(pocet), std::stoi(cena)));
        }
    }

    void Odstran_Vyprodane() {
        for (auto it = polozky.begin(); it != polozky.end(); ++it) {
            if ((*it)->pocet == 0) {
                polozky.erase(it);
            }
        }
    }

    double Prumerna_Cena() {
        int soucet = 0;
        for (auto p : polozky) {
            soucet += p->cena;
        }
        return soucet / polozky.size();
    }

    void Vypis() {
        for (auto p : polozky) {
            std::cout << p->nazev << " " << p->pocet << " ks " << p->cena << " Kc" << std::endl;
        }
    }

    int Pocet() {
        return polozky.size();
    }
};
