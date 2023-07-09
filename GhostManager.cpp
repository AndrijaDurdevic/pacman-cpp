#include <array>
#include <cmath>
#include <SFML/Graphics.hpp>

#include "Global.h"
//#include "Pacman.h"
#include "Ghost.h"
#include "GhostManager.h"
#include "DetekcijaKolizije.h"
GhostManager::GhostManager(std::array<Pozicija, 4> pozicije):
    duhovi({ Ghost(0), Ghost(1), Ghost(2), Ghost(3) })
{
    bjezi = false;
    for(int i = 0; i < 4; i++){
        duhovi[i].postavi_poziciju(pozicije[i].x, pozicije[i].y);
    }
}

void GhostManager::drawGhosts(sf::RenderWindow& prozor){
    for(int i = 0; i < 4; i++){
        //Ghost* duh = getGhosts(i);
        duhovi[i].draw(prozor);
    }
}

// void GhostManager::getGhosts(){
//     return duhovi;
// }

void GhostManager::resetGhosts(std::array<Pozicija, 4> pozicija_duhova){
    bjeziMode(false);
    for(int i = 0; i < 4; i++){
        duhovi[i].ozivi();
        duhovi[i].postavi_poziciju(pozicija_duhova[i].x, pozicija_duhova[i].y);
        duhovi[i].postavi_origin(pozicija_duhova[i].x, pozicija_duhova[i].y);
    }
}

std::array<Ghost, 4> GhostManager::getGhosts(){
    //if(id > 3 || id < 0) exit -1;
    return duhovi;
}

void GhostManager::update(std::array<std::array<Sadrzaj, VISINA_MAPE>, SIRINA_MAPE>& mapa, Pacman& pacman){
    duhovi[0].update2(mapa, pacman);
    duhovi[1].update2(mapa, pacman);
    duhovi[2].update3(mapa, pacman);
    duhovi[3].update4(mapa, pacman, duhovi[0]);
}

void GhostManager::bjeziMode(bool onOff){
    bjezi = onOff;
    for(int i = 0; i < 4; i++){
        duhovi[i].bjezi_mode(onOff);
    }
}

void GhostManager::blinkMode(){
    for(int i = 0; i < 4; i++){
        duhovi[i].blink_mode();
    }
}

bool GhostManager::isCollision(Pacman pacman, int& HIGH_SCORE){
    for(int i = 0; i < 4; i++){
        if(duhovi[i].isPojeden()) continue;
        Pozicija duh_pozicija = duhovi[i].dohvati_poziciju();
        Pozicija pacman_pozicija = pacman.dohvati_poziciju();
        if(kolizija(pacman_pozicija, duh_pozicija)){
            if(!duhovi[i].isBjezi()) return true;
            if(duhovi[i].isBjezi()){
                duhovi[i].pojeden_mode();
                HIGH_SCORE += 100;
            }
        }
    }
    return false;
}

