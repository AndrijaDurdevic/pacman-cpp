#pragma once

#include "Global.h"

class Pacman
{
    int smjer;
    int animacija;
    int brzina;
    Pozicija pozicija;

public:
    Pacman();
    void draw(sf::RenderWindow& prozor);
    void postavi_poziciju(int x, int y);
    Pozicija dohvati_poziciju();
    int dohvati_smjer();
    bool update(std::array<std::array<Sadrzaj, VISINA_MAPE>, SIRINA_MAPE>& mapa, int& HIGH_SCORE);
    void init();
};