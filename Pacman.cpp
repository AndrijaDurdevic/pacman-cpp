#include <array>
#include <cmath>
#include <SFML/Graphics.hpp>

#include "Pacman.h"

Pacman::Pacman()
{
    pozicija.x = 0;
    pozicija.y = 0;
    //mora se ogranicit brzina osvjezavanja da ovo ima smisla
    brzina = 2;
    smjer = 0;
    animacija = 0;
}

void Pacman::init()
{
    smjer = 0;
}

void Pacman::draw(sf::RenderWindow& prozor)
{
    sf::Sprite sprite;
    static sf::Texture texture;

    sprite.setPosition(pozicija.x, pozicija.y);

    if (texture.getSize().x == 0) texture.loadFromFile("Pacman" + std::to_string(VELICINA_POLJA) + ".png");

    sprite.setTexture(texture);
    //animacija
    if(smjer == 0){
         sprite.setTextureRect(sf::IntRect(0, 0, VELICINA_POLJA, VELICINA_POLJA));
         animacija = 0;
    }
    else{
        sprite.setTextureRect(sf::IntRect(animacija * VELICINA_POLJA, (smjer-1) * VELICINA_POLJA, VELICINA_POLJA, VELICINA_POLJA));
        animacija = (animacija + 1) % 6;
    }

    //sprite.setTextureRect(sf::IntRect(VELICINA_POLJA * frame, 0, VELICINA_POLJA, VELICINA_POLJA));

    prozor.draw(sprite);

    if(pozicija.x < 0){
        sf::Sprite sprite2;
        sprite2.setPosition(pozicija.x + SIRINA_MAPE * VELICINA_POLJA, pozicija.y);
        sprite2.setTexture(texture);
        sprite2.setTextureRect(sf::IntRect(VELICINA_POLJA, VELICINA_POLJA, VELICINA_POLJA, VELICINA_POLJA));
        prozor.draw(sprite2);
    }
    if(pozicija.x > SIRINA_MAPE * VELICINA_POLJA - VELICINA_POLJA){
        sf::Sprite sprite2;
        sprite2.setPosition(pozicija.x - SIRINA_MAPE * VELICINA_POLJA, pozicija.y);
        sprite2.setTexture(texture);
        sprite2.setTextureRect(sf::IntRect(VELICINA_POLJA, VELICINA_POLJA, VELICINA_POLJA, VELICINA_POLJA));
        prozor.draw(sprite2);
    }
}

void Pacman::postavi_poziciju(int x, int y)
{
    pozicija = {x,y};
}

Pozicija Pacman::dohvati_poziciju()
{
    return pozicija;
}

int Pacman::dohvati_smjer()
{
    return smjer;
}

//true ako smo pojeli turbo
bool Pacman::update(std::array<std::array<Sadrzaj, VISINA_MAPE>, SIRINA_MAPE>& mapa, int& HIGH_SCORE)
{
    bool promjena_smjera = false;
    int stari_smjer = smjer;
    bool dostupno = true;
    //treba napravit da se ponudi samo ono kaj moze napravit pomak tak da nema zadrske
    if(pozicija.x + brzina <  VISINA_MAPE * VELICINA_POLJA - VELICINA_POLJA)
    {
        if(mapa[(pozicija.x + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] == Sadrzaj::Zid){
            dostupno = false;
        }
        if(mapa[(pozicija.x + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA][(pozicija.y + VELICINA_POLJA - 1) / VELICINA_POLJA] == Sadrzaj::Zid){
            dostupno = false;
        }
        if (1 == sf::Keyboard::isKeyPressed(sf::Keyboard::Right) && dostupno)
        {
            smjer = 1;
            promjena_smjera = true;
        }
        // if(smjer == 1 && !dostupno) smjer = 0;
    }
    // else if(smjer == 1) smjer = 0;
    dostupno = true;

    if(pozicija.x - brzina >  0)
    {
        if(mapa[(pozicija.x - brzina) / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] == Sadrzaj::Zid){
            dostupno = false;
        }
        if(mapa[(pozicija.x - brzina) / VELICINA_POLJA][(pozicija.y + VELICINA_POLJA - 1) / VELICINA_POLJA] == Sadrzaj::Zid){
            dostupno = false;
        }
        if (1 == sf::Keyboard::isKeyPressed(sf::Keyboard::Left) && dostupno)
        {
            smjer = 3;
            promjena_smjera = true;
        }
        // if(smjer == 3 && !dostupno) smjer = 0;
    }
    // else if(smjer == 3) smjer = 0;
    dostupno = true;

    if(pozicija.y + brzina <  SIRINA_MAPE * VELICINA_POLJA - VELICINA_POLJA)
    {
        //za dolje moramo provjerit i prolaz
        if(mapa[(pozicija.x / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Zid || mapa[(pozicija.x / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Prolaz){
            dostupno = false;
        }
        if(mapa[((pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Zid || mapa[((pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Prolaz){
            dostupno = false;
        }
        if (1 == sf::Keyboard::isKeyPressed(sf::Keyboard::Down) && dostupno)
        {
            smjer = 4;
            promjena_smjera = true;
        }
        // if(smjer == 4 && !dostupno) smjer = 0;
    }
    // else if(smjer == 4) smjer = 0;
    dostupno = true;

    if(pozicija.y - brzina >  0)
    {
        if(mapa[pozicija.x / VELICINA_POLJA][(pozicija.y - brzina) / VELICINA_POLJA] == Sadrzaj::Zid){
            dostupno = false;
        }
        if(mapa[(pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA][(pozicija.y - brzina) / VELICINA_POLJA] == Sadrzaj::Zid){
            dostupno = false;
        }
        if (1 == sf::Keyboard::isKeyPressed(sf::Keyboard::Up) && dostupno)
        {
            smjer = 2;
            promjena_smjera = true;
        }
        // if(smjer == 2 && !dostupno) smjer = 0;
    }
    // else if(smjer == 2) smjer = 0;
    
    switch (smjer) {
        // 1 i 2 su lijevo i desno pa treba spojit (prebaci lokaciju i jos promjeni crtanje)
        case 1:
            //ako je na rubu samo prebaci na drugu stranu
            if (pozicija.x + brzina > SIRINA_MAPE * VELICINA_POLJA - VELICINA_POLJA) {
                // pozicija.x = SIRINA_MAPE * VELICINA_POLJA - VELICINA_POLJA;
                // smjer = 0;
                pozicija.x = 0;
                break;
            }
            //mici se dok ne napravi koliziju
            for(int i = 1; i <= brzina ; i++){
                pozicija.x += 1;
                if(mapa[(pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] == Sadrzaj::Zid){
                    if(promjena_smjera) smjer = stari_smjer;
                    pozicija.x -= i;
                    break;
                }
                if(mapa[(pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA][(pozicija.y + VELICINA_POLJA - 1) / VELICINA_POLJA] == Sadrzaj::Zid){
                    if(promjena_smjera) smjer = stari_smjer;
                    pozicija.x -= i;
                    break;
                }
            }
            // if (pozicija.x >= SIRINA_MAPE * VELICINA_POLJA - VELICINA_POLJA) {
            //     pozicija.x = SIRINA_MAPE * VELICINA_POLJA - VELICINA_POLJA;
            //     smjer = 0;
            //     // pozicija.x = 0;
            //     // smjer = 2;
            // }
            break;
        case 3:
            //ako je na rubu samo prebaci na drugu stranu
            if (pozicija.x - brzina < 0) {
                // pozicija.x = SIRINA_MAPE * VELICINA_POLJA - VELICINA_POLJA;
                // smjer = 0;
                pozicija.x = SIRINA_MAPE * VELICINA_POLJA - VELICINA_POLJA;
                break;
            }
            for(int i = 1; i <= brzina ; i++){
                pozicija.x -= 1;
                if(mapa[pozicija.x / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] == Sadrzaj::Zid){
                    if(promjena_smjera) smjer = stari_smjer;
                    pozicija.x += i;
                    break;
                }
                if(mapa[pozicija.x / VELICINA_POLJA][(pozicija.y + VELICINA_POLJA - 1) / VELICINA_POLJA] == Sadrzaj::Zid){
                    if(promjena_smjera) smjer = stari_smjer;
                    pozicija.x += i;
                    break;
                }
            }
            // if (pozicija.x < 0) {
            //     pozicija.x = 0;
            //     smjer = 0;
            //     // pozicija.x = VISINA_MAPE * VELICINA_POLJA - VELICINA_POLJA;
            //     // smjer = 1;
            // }
            break;
        case 2:
            for(int i = 1; i <= brzina ; i++){
                pozicija.y -= 1;
                if(mapa[pozicija.x / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] == Sadrzaj::Zid){
                    if(promjena_smjera) smjer = stari_smjer;
                    pozicija.y += i;
                    break;
                }
                if(mapa[(pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] == Sadrzaj::Zid){
                    if(promjena_smjera) smjer = stari_smjer;
                    pozicija.y += i;
                    break;
                }
            }
            if (pozicija.y <= 0) {
                pozicija.y = 0;
                smjer = 0;
            }
            break;
        case 4:
            for(int i = 1; i <= brzina ; i++){
                pozicija.y += 1;
                if(mapa[(pozicija.x / VELICINA_POLJA)][((pozicija.y + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Zid){
                    if(promjena_smjera) smjer = stari_smjer;
                    pozicija.y -= i;
                    break;
                }
                if(mapa[((pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA)][((pozicija.y + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Zid){
                    if(promjena_smjera) smjer = stari_smjer;
                    pozicija.y -= i;
                    break;
                }
            }
            if (pozicija.y >= SIRINA_MAPE * VELICINA_POLJA - VELICINA_POLJA) {
                pozicija.y = SIRINA_MAPE * VELICINA_POLJA - VELICINA_POLJA;
                smjer = 0;
            }
    }

    //skupi hranu
    if(mapa[pozicija.x / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] == Sadrzaj::Hrana)
    {
        mapa[pozicija.x / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] = Sadrzaj::Prazno;
        HIGH_SCORE += 15;
    }
    //skupi hranu
    if(mapa[pozicija.x / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] == Sadrzaj::Turbo)
    {
        mapa[pozicija.x / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] = Sadrzaj::Prazno;
        return true;
    }
    return false;
}