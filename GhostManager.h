#pragma once

#include<array>
#include "Global.h"
#include "Ghost.h"
#include "Pacman.h"

class GhostManager
{
    // int smjer;
    // int brzina;
    std::array<Ghost, 4> duhovi;
    bool bjezi;

public:
    GhostManager(std::array<Pozicija, 4> pozicije);
    // std::array<Ghost, 4> getGhosts();
    std::array<Ghost, 4> getGhosts();
    void resetGhosts(std::array<Pozicija, 4> pozicija_duhova);
    void drawGhosts(sf::RenderWindow& prozor);
    void update(std::array<std::array<Sadrzaj, VISINA_MAPE>, SIRINA_MAPE>& mapa);
    void init();
	void update(std::array<std::array<Sadrzaj, VISINA_MAPE>, SIRINA_MAPE>& mapa, Pacman& pacman);
    bool isCollision(Pacman pacman, int& HIGH_SCORE);
    void bjeziMode(bool onOff);
    void blinkMode();
};