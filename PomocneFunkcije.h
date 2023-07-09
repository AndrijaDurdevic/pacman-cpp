#pragma once

#include "Global.h"
#include "Pacman.h"
#include "GhostManager.h"

std::array<std::array<Sadrzaj, VISINA_MAPE>, SIRINA_MAPE> procesiraj_skicu(const std::array<std::string, VISINA_MAPE>& skica_mape, Pacman& pacman, std::array<Pozicija, 4>& pozicije_duhova);

void nacrtaj_mapu(const std::array<std::array<Sadrzaj, VISINA_MAPE>, SIRINA_MAPE>& mapa, sf::RenderWindow& prozor);

bool pobjeda(const std::array<std::array<Sadrzaj, VISINA_MAPE>, SIRINA_MAPE>& mapa);

void ispisPobjeda(sf::RenderWindow& prozor);

void ispisTryAgain(sf::RenderWindow& prozor);

void ispisGameOver(sf::RenderWindow& prozor);

void ispisHighScore(sf::RenderWindow& prozor, int HIGH_SCORE);

void ispisZivoti(sf::RenderWindow& prozor, int br_zivota);

void ispisPocetak(sf::RenderWindow& prozor);