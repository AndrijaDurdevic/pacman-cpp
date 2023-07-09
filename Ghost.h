#pragma once

#include "Global.h"
#include "Pacman.h"

class Ghost
{
    int id;
    int smjer;
    int zadnji_smjer;
    int brzina;
    Pozicija pozicija;
    bool izasao;
    bool bjezi;
    bool blink;
    int blink_control;
    bool pojeden;
    //samo za id=2 al kaj sad
    bool premaPacmanu;
    Pozicija origin;
    int usporiNaRubu;

public:
    Ghost(int i);
    void draw(sf::RenderWindow& prozor);
    //void postavi_poziciju(int x, int y);
    Pozicija dohvati_poziciju();
    void update(std::array<std::array<Sadrzaj, VISINA_MAPE>, SIRINA_MAPE>& mapa);
    void init();
    int getId();
    void setPosition(Pozicija pozicija);
    void postavi_poziciju(int x, int y);
    void postavi_origin(int x, int y);
    void napraviPomak(std::array<std::array<Sadrzaj, VISINA_MAPE>, SIRINA_MAPE>& mapa);
    //void reset();
    void update1(std::array<std::array<Sadrzaj, VISINA_MAPE>, SIRINA_MAPE>& mapa, Pacman pacman);
    void update2(std::array<std::array<Sadrzaj, VISINA_MAPE>, SIRINA_MAPE>& mapa, Pacman pacman);
    void update3(std::array<std::array<Sadrzaj, VISINA_MAPE>, SIRINA_MAPE>& mapa, Pacman pacman);
    void update4(std::array<std::array<Sadrzaj, VISINA_MAPE>, SIRINA_MAPE>& mapa, Pacman pacman, Ghost crveni);
    void bjezi_mode(bool onOff);
    void blink_mode();
    void ozivi();
    void pojeden_mode();
    bool isPojeden();
    bool isBjezi();
};