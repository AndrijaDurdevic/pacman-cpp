#include <array>
#include <cmath>
#include <random>
#include <SFML/Graphics.hpp>

#include "Ghost.h"
#include "DetekcijaKolizije.h"

Ghost::Ghost(int i){
    smjer = 0;
    zadnji_smjer = 2;
    brzina = 1;
    id = i;
    pozicija.x = 3*VELICINA_POLJA;
    pozicija.y = 3*VELICINA_POLJA;
    origin.x = 3*VELICINA_POLJA;
    origin.y = 3*VELICINA_POLJA;
    // origin_x = 0;
    // origin_y = 0;
    izasao = false;
    bjezi = false;
    pojeden = false;
    blink = false;
    premaPacmanu = true;
    usporiNaRubu = 0;
    blink_control = 0;
}

int Ghost::getId(){
    return id;
}

void Ghost::postavi_origin(int x, int y){
    origin = {x,y};
}

void Ghost::postavi_poziciju(int x, int y){
    pozicija = {x,y};
    izasao = false;
}

void Ghost::bjezi_mode(bool onOff){
    if(onOff && !blink && !bjezi && !pojeden){
        if(smjer != 0) smjer = (smjer+1) % 4 + 1;
        zadnji_smjer = (zadnji_smjer+1) % 4 + 1;
    }
    bjezi = onOff;
    blink = false;
}

void Ghost::blink_mode(){
    blink = true;
}

void Ghost::pojeden_mode(){
    pojeden = true;
    bjezi_mode(false);
}

void Ghost::ozivi(){
    pojeden = false;
    premaPacmanu = true;
}

//DEPRICATED remove
void Ghost::setPosition(Pozicija pozicija){
    pozicija.x = pozicija.x;
    pozicija.y = pozicija.y;
    izasao = false;
    return;
}

bool Ghost::isPojeden(){
    return pojeden;
}

bool Ghost::isBjezi(){
    return bjezi;
}


// void Ghost::reset(){
//     pozicija.x = origin.x;
//     pozicija.y = origin.y;
// }

void Ghost::draw(sf::RenderWindow& prozor)
{
    sf::Sprite tjelo;
    sf::Sprite oci;
    static sf::Texture texture;

    tjelo.setPosition(pozicija.x, pozicija.y);
    oci.setPosition(pozicija.x, pozicija.y);

    if (texture.getSize().x == 0) texture.loadFromFile("Ghost" + std::to_string(VELICINA_POLJA) + ".png");

    tjelo.setTexture(texture);
    tjelo.setTextureRect(sf::IntRect(VELICINA_POLJA, 0, VELICINA_POLJA, VELICINA_POLJA));

    oci.setTexture(texture);
    oci.setTextureRect(sf::IntRect(VELICINA_POLJA, VELICINA_POLJA, VELICINA_POLJA, VELICINA_POLJA));

    //tjelo.setTextureRect(sf::IntRect(VELICINA_POLJA * frame, 0, VELICINA_POLJA, VELICINA_POLJA));
    if(blink){
        blink_control = (blink_control + 1) % 2;
    }
    if(bjezi && (!blink || (blink && blink_control == 1)))
        tjelo.setColor(sf::Color(232, 229, 229));
    else
        switch (id)
        {
            case 0:
            {
                //Red color
                tjelo.setColor(sf::Color(255, 0, 0));
                //tjelo.setPosition(pozicija.x, pozicija.y);
                //oci.setPosition(pozicija.x, pozicija.y);

                break;
            }
            case 1:
            {
                //Pink color
                tjelo.setColor(sf::Color(255, 182, 255));
                //tjelo.setPosition(pozicija.x + VELICINA_POLJA, pozicija.y);
                //oci.setPosition(pozicija.x + VELICINA_POLJA, pozicija.y);
                
                break;
            }
            case 2:
            {
                //Cyan color (I still don't understand why they called it blue)
                tjelo.setColor(sf::Color(0, 255, 255));
                // tjelo.setPosition(pozicija.x + VELICINA_POLJA*2, pozicija.y);
                // oci.setPosition(pozicija.x + VELICINA_POLJA*2, pozicija.y);

                break;
            }
            case 3:
            {
                //Orange color
                tjelo.setColor(sf::Color(255, 182, 85));
                // tjelo.setPosition(pozicija.x + VELICINA_POLJA*3, pozicija.y);
                // oci.setPosition(pozicija.x + VELICINA_POLJA*3, pozicija.y);
            }
        }

    if(!pojeden)prozor.draw(tjelo);
    prozor.draw(oci);

    if(pozicija.x < 0){
        sf::Sprite tjelo2;
        tjelo2.setPosition(pozicija.x + SIRINA_MAPE * VELICINA_POLJA, pozicija.y);
        tjelo2.setTexture(texture);
        tjelo2.setTextureRect(sf::IntRect(VELICINA_POLJA, 0, VELICINA_POLJA, VELICINA_POLJA));
        prozor.draw(tjelo2);

        sf::Sprite oci2;
        oci2.setPosition(pozicija.x + SIRINA_MAPE * VELICINA_POLJA, pozicija.y);
        oci2.setTexture(texture);
        oci2.setTextureRect(sf::IntRect(VELICINA_POLJA, VELICINA_POLJA, VELICINA_POLJA, VELICINA_POLJA));
        prozor.draw(oci2);
    }
    if(pozicija.x > SIRINA_MAPE * VELICINA_POLJA - VELICINA_POLJA){
        sf::Sprite tjelo2;
        tjelo2.setPosition(pozicija.x - SIRINA_MAPE * VELICINA_POLJA, pozicija.y);
        tjelo2.setTexture(texture);
        tjelo2.setTextureRect(sf::IntRect(VELICINA_POLJA, VELICINA_POLJA, VELICINA_POLJA, VELICINA_POLJA));
        prozor.draw(tjelo2);

        sf::Sprite oci2;
        oci2.setPosition(pozicija.x - SIRINA_MAPE * VELICINA_POLJA, pozicija.y);
        oci2.setTexture(texture);
        oci2.setTextureRect(sf::IntRect(VELICINA_POLJA, 0, VELICINA_POLJA, VELICINA_POLJA));
        prozor.draw(oci2);
    }
}

Pozicija Ghost::dohvati_poziciju()
{
    return pozicija;
}

void Ghost::napraviPomak(std::array<std::array<Sadrzaj, VISINA_MAPE>, SIRINA_MAPE>& mapa){
    switch (smjer) {
        // 1 i 3 su lijevo i desno pa treba spojit (prebaci lokaciju i jos promjeni crtanje)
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
                //uspori na portalima
                if(pozicija.x >= SIRINA_MAPE * VELICINA_POLJA - 2*VELICINA_POLJA || pozicija.x <= VELICINA_POLJA){
                    if(usporiNaRubu){
                    pozicija.x += 1;
                    }
                    usporiNaRubu = (usporiNaRubu + 1) % 2;
                }
                else{
                    pozicija.x += 1;
                }
                if(mapa[(pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] == Sadrzaj::Zid){
                    // if(promjena_smjera) smjer = stari_smjer;
                    // else 
                    smjer = 0;
                    pozicija.x -= i;
                    break;
                }
                if(mapa[(pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA][(pozicija.y + VELICINA_POLJA - 1) / VELICINA_POLJA] == Sadrzaj::Zid){
                    // if(promjena_smjera) smjer = stari_smjer;
                    // else 
                    smjer = 0;
                    pozicija.x -= i;
                    break;
                }
            }
            break;
        case 2:
            for(int i = 1; i <= brzina ; i++){
                pozicija.y -= 1;
                if(mapa[pozicija.x / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] == Sadrzaj::Zid){
                    // if(promjena_smjera) smjer = stari_smjer;
                    // else 
                    smjer = 0;
                    pozicija.y += i;
                    break;
                }
                if(mapa[(pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] == Sadrzaj::Zid){
                    // if(promjena_smjera) smjer = stari_smjer;
                    // else 
                    smjer = 0;
                    pozicija.y += i;
                    break;
                }
            }
            if (pozicija.y <= 0) {
                pozicija.y = 0;
                smjer = 0;
            }
            break;
        case 3:
            //ako je na rubu samo prebaci na drugu stranu
            if (pozicija.x - brzina < 0) {
                pozicija.x = SIRINA_MAPE * VELICINA_POLJA - VELICINA_POLJA;
                break;
            }
            for(int i = 1; i <= brzina ; i++){
                //uspori na portalima
                if(pozicija.x >= SIRINA_MAPE * VELICINA_POLJA - 2*VELICINA_POLJA || pozicija.x <= VELICINA_POLJA){
                    if(usporiNaRubu){
                    pozicija.x -= 1;
                    }
                    usporiNaRubu = (usporiNaRubu + 1) % 2;
                }
                else{
                    pozicija.x -= 1;
                }
                if(mapa[pozicija.x / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] == Sadrzaj::Zid){
                    // if(promjena_smjera) smjer = stari_smjer;
                    // else 
                    smjer = 0;
                    pozicija.x += i;
                    break;
                }
                if(mapa[pozicija.x / VELICINA_POLJA][(pozicija.y + VELICINA_POLJA - 1) / VELICINA_POLJA] == Sadrzaj::Zid){
                    // if(promjena_smjera) smjer = stari_smjer;
                    // else 
                    smjer = 0;
                    pozicija.x += i;
                    break;
                }
            }
            break;
        case 4:
            for(int i = 1; i <= brzina ; i++){
                pozicija.y += 1;
                if(mapa[(pozicija.x / VELICINA_POLJA)][((pozicija.y + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Zid){
                    // if(promjena_smjera) smjer = stari_smjer;
                    // else 
                    smjer = 0;
                    pozicija.y -= i;
                    break;
                }
                if(mapa[((pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA)][((pozicija.y + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Zid){
                    // if(promjena_smjera) smjer = stari_smjer;
                    // else 
                    smjer = 0;
                    pozicija.y -= i;
                    break;
                }
                if(!pojeden){
                    if(mapa[(pozicija.x / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Prolaz){
                        // if(promjena_smjera) smjer = stari_smjer;
                        // else 
                        smjer = 0;
                        pozicija.y -= i;
                        break;
                    }
                    if(mapa[((pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Prolaz){
                        // if(promjena_smjera) smjer = stari_smjer;
                        // else 
                        smjer = 0;
                        pozicija.y -= i;
                        break;
                    }
                }
            }
            if (pozicija.y >= SIRINA_MAPE * VELICINA_POLJA - VELICINA_POLJA) {
                pozicija.y = SIRINA_MAPE * VELICINA_POLJA - VELICINA_POLJA;
                smjer = 0;
            }
    }

    if(mapa[(pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] == Sadrzaj::Prolaz){
        izasao = true;
    }
    if(kolizija(pozicija, origin)){
        pojeden = false;
        izasao = false;
        bjezi = false;
    }
    
}

//RANDOM KRETNJE(DEPRICATED)
void Ghost::update(std::array<std::array<Sadrzaj, VISINA_MAPE>, SIRINA_MAPE>& mapa){
    bool promjena_smjera = false;
    int stari_smjer = smjer;
    //generirat random broj 1-4
    int novi_smjer = rand() % 4 + 1;

    //s tim brojem imamo for(cetri puta) broj se modulo okrece i sa case switch provjeravamo moze li otici tamo
    for(int cetiri_puta = 0; cetiri_puta < 4; cetiri_puta++)
    {
        bool dostupno = true; //default
        //ako je novi smjer vracanje u nazad - idi dalje
        if(!izasao && stari_smjer != 0 && (novi_smjer - stari_smjer + 2 ) % 4 == 0) continue;
        if(izasao && (novi_smjer - zadnji_smjer + 2 ) % 4 == 0) continue;
        switch (novi_smjer){
            //desno
            case 1:
                if(pozicija.x + brzina <  VISINA_MAPE * VELICINA_POLJA - VELICINA_POLJA)
                {
                    if(mapa[(pozicija.x + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if(mapa[(pozicija.x + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA][(pozicija.y + VELICINA_POLJA - 1) / VELICINA_POLJA] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if (dostupno)
                    {
                        smjer = 1;
                        zadnji_smjer = 1;
                        promjena_smjera = true;
                    }
                    // else if(smjer == 1)
                    // {
                    //     smjer = 0;
                    // }
                }
                break;
            case 2:
                if(pozicija.y - brzina >  0)
                {
                    if(mapa[pozicija.x / VELICINA_POLJA][(pozicija.y - brzina) / VELICINA_POLJA] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if(mapa[(pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA][(pozicija.y - brzina) / VELICINA_POLJA] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if (dostupno)
                    {
                        smjer = 2;
                        zadnji_smjer = 2;
                        promjena_smjera = true;
                    }
                    // else if(smjer == 2)
                    // {
                    //     smjer = 0;
                    // }
                }
                break;
            case 3:
                if(pozicija.x - brzina >  0)
                {
                    if(mapa[(pozicija.x - brzina) / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if(mapa[(pozicija.x - brzina) / VELICINA_POLJA][(pozicija.y + VELICINA_POLJA - 1) / VELICINA_POLJA] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if (dostupno)
                    {
                        smjer = 3;
                        zadnji_smjer = 3;
                        promjena_smjera = true;
                    }
                    else if(smjer == 3)
                    {
                        smjer = 0;
                    }
                }
                break;
            case 4:
                if(pozicija.y + brzina <  SIRINA_MAPE * VELICINA_POLJA - VELICINA_POLJA)
                {
                    //za dolje moramo provjerit i prolaz
                    if(mapa[(pozicija.x / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if(mapa[((pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if(izasao){
                        if(mapa[(pozicija.x / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Prolaz){
                            dostupno = false;
                        }
                        if(mapa[((pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Prolaz){
                            dostupno = false;
                        }
                    }
                    if (dostupno)
                    {
                        smjer = 4;
                        zadnji_smjer = 4;
                        promjena_smjera = true;
                    }
                    // else if(smjer == 4)
                    // {
                    //     smjer = 0;
                    // }
                }
        }
        if(promjena_smjera) break;
        //isprobaj sljedeci smjer
        novi_smjer = novi_smjer % 4 + 1;
    }

    napraviPomak(mapa);
}

void Ghost::update1(std::array<std::array<Sadrzaj, VISINA_MAPE>, SIRINA_MAPE>& mapa, Pacman pacman){
    //uzimamo kod od opcenite ali radimo razliku da smjerovi koji vode prema pacmanu dobe prednost
    //dio s promjenom smjera radimo dva puta, drugi put u slucaju da prvi put nismo nista nasli
    //prvi put uz standardna ogranicenja, pazimo da ne odemo u smjerovima koji ne vode k pakmanu

    bool promjena_smjera = false;
    int stari_smjer = smjer;
    //generirat random broj 1-4
    int novi_smjer;//rand() % 4 + 1;
    int target_x{};
    int target_y{};
    if(pojeden){
        target_x = origin.x;
        target_y = origin.y;
    }
    else if(!bjezi){
        target_x = pacman.dohvati_poziciju().x;
        target_y = pacman.dohvati_poziciju().y;
    }
    else{
        target_x = VELICINA_POLJA * VISINA_MAPE;
        target_y = 0;
    }

    for(novi_smjer = 4; novi_smjer > 0; novi_smjer--)
    {
        bool dostupno = true; //default
        // ako ne vodi pacmanu - idi dalje
        // ako je novi smjer lijevo ili desno
        if(izasao){
            if(novi_smjer % 2 == 1){
                if(pozicija.x == target_x) continue;
                if(pozicija.x < target_x && novi_smjer != 1) continue;
                if(pozicija.x > target_x && novi_smjer != 3) continue;
            }
            //ako je novi smjer gore ili dolje
            if(novi_smjer % 2 == 0){
                if(pozicija.y == target_y) continue;
                if(pozicija.y < target_y && novi_smjer != 4) continue;
                if(pozicija.y > target_y && novi_smjer != 2) continue;
            }
        }
        //ako je novi smjer vracanje u nazad - idi dalje
        if(!izasao && stari_smjer != 0 && (novi_smjer - stari_smjer + 2 ) % 4 == 0) continue;
        if(izasao && (novi_smjer - zadnji_smjer + 2 ) % 4 == 0) continue;
        //if(stari_smjer == 0 && (novi_smjer - zadnji_smjer + 2 ) % 4 == 0) continue;
        switch (novi_smjer){
            //desno
            case 1:
                if(pozicija.x + brzina <  VISINA_MAPE * VELICINA_POLJA - VELICINA_POLJA)
                {
                    if(mapa[(pozicija.x + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if(mapa[(pozicija.x + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA][(pozicija.y + VELICINA_POLJA - 1) / VELICINA_POLJA] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if (dostupno)
                    {
                        smjer = 1;
                        zadnji_smjer = 1;
                        promjena_smjera = true;
                    }
                    // else if(smjer == 1)
                    // {
                    //     smjer = 0;
                    // }
                }
                break;
            case 2:
                if(pozicija.y - brzina >  0)
                {
                    if(mapa[pozicija.x / VELICINA_POLJA][(pozicija.y - brzina) / VELICINA_POLJA] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if(mapa[(pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA][(pozicija.y - brzina) / VELICINA_POLJA] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if (dostupno)
                    {
                        smjer = 2;
                        zadnji_smjer = 2;
                        promjena_smjera = true;
                    }
                    // else if(smjer == 2)
                    // {
                    //     smjer = 0;
                    // }
                }
                break;
            case 3:
                if(pozicija.x - brzina >  0)
                {
                    if(mapa[(pozicija.x - brzina) / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if(mapa[(pozicija.x - brzina) / VELICINA_POLJA][(pozicija.y + VELICINA_POLJA - 1) / VELICINA_POLJA] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if (dostupno)
                    {
                        smjer = 3;
                        zadnji_smjer = 3;
                        promjena_smjera = true;
                    }
                    // else if(smjer == 3)
                    // {
                    //     smjer = 0;
                    // }
                }
                break;
            case 4:
                if(pozicija.y + brzina <  SIRINA_MAPE * VELICINA_POLJA - VELICINA_POLJA)
                {
                    //za dolje moramo provjerit i prolaz
                    if(mapa[(pozicija.x / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if(mapa[((pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if(izasao && !pojeden){
                        if(mapa[(pozicija.x / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Prolaz){
                            dostupno = false;
                        }
                        if(mapa[((pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Prolaz){
                            dostupno = false;
                        }
                    }
                    if (dostupno)
                    {
                        smjer = 4;
                        zadnji_smjer = 4;
                        promjena_smjera = true;
                    }
                }
        }
        //isprobaj sljedeci smjer
        //novi_smjer = (novi_smjer % 4) + 1;
        if(promjena_smjera) break;
    }

    //drugi krug, provjeravamo one koje nismo provjerili u proslom krugu(da ne zapne)
    if(smjer == 0 && izasao){
        //s tim brojem imamo for(cetri puta) broj se modulo okrece i sa case switch provjeravamo moze li otici tamo
        for(novi_smjer = 4; novi_smjer > 0; novi_smjer--)
        {
            bool dostupno = true; //default
            // if(izasao){
            //     if(novi_smjer % 2 == 1){
            //         if(pozicija.x >= target_x && novi_smjer != 1) continue;
            //         if(pozicija.x <= target_x && novi_smjer != 3) continue;
            //     }
            //     //ako je novi smjer gore ili dolje
            //     if(novi_smjer % 2 == 0){
            //         if(pozicija.y >= target_y && novi_smjer != 4) continue;
            //         if(pozicija.y <= target_y && novi_smjer != 2) continue;
            //     }
            // }
            //ako je novi smjer vracanje u nazad - idi dalje
            if((novi_smjer - zadnji_smjer + 2 ) % 4 == 0) continue;
            switch (novi_smjer){
                //desno
                case 1:
                    if(pozicija.x + brzina <  VISINA_MAPE * VELICINA_POLJA - VELICINA_POLJA)
                    {
                        if(mapa[(pozicija.x + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] == Sadrzaj::Zid){
                            dostupno = false;
                        }
                        if(mapa[(pozicija.x + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA][(pozicija.y + VELICINA_POLJA - 1) / VELICINA_POLJA] == Sadrzaj::Zid){
                            dostupno = false;
                        }
                        if (dostupno)
                        {
                            smjer = 1;
                            zadnji_smjer = 1;
                            promjena_smjera = true;
                        }
                        // else if(smjer == 1)
                        // {
                        //     smjer = 0;
                        // }
                    }
                    break;
                case 2:
                    if(pozicija.y - brzina >  0)
                    {
                        if(mapa[pozicija.x / VELICINA_POLJA][(pozicija.y - brzina) / VELICINA_POLJA] == Sadrzaj::Zid){
                            dostupno = false;
                        }
                        if(mapa[(pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA][(pozicija.y - brzina) / VELICINA_POLJA] == Sadrzaj::Zid){
                            dostupno = false;
                        }
                        if (dostupno)
                        {
                            smjer = 2;
                            zadnji_smjer = 2;
                            promjena_smjera = true;
                        }
                        // else if(smjer == 2)
                        // {
                        //     smjer = 0;
                        // }
                    }
                    break;
                case 3:
                    if(pozicija.x - brzina >  0)
                    {
                        if(mapa[(pozicija.x - brzina) / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] == Sadrzaj::Zid){
                            dostupno = false;
                        }
                        if(mapa[(pozicija.x - brzina) / VELICINA_POLJA][(pozicija.y + VELICINA_POLJA - 1) / VELICINA_POLJA] == Sadrzaj::Zid){
                            dostupno = false;
                        }
                        if (dostupno)
                        {
                            smjer = 3;
                            zadnji_smjer = 3;
                            promjena_smjera = true;
                        }
                        // else if(smjer == 3)
                        // {
                        //     smjer = 0;
                        // }
                    }
                    break;
                case 4:
                    if(pozicija.y + brzina <  SIRINA_MAPE * VELICINA_POLJA - VELICINA_POLJA)
                    {
                        //za dolje moramo provjerit i prolaz
                        if(mapa[(pozicija.x / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Zid){
                            dostupno = false;
                        }
                        if(mapa[((pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Zid){
                            dostupno = false;
                        }
                        if(izasao && !pojeden){
                            if(mapa[(pozicija.x / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Prolaz){
                                dostupno = false;
                            }
                            if(mapa[((pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Prolaz){
                                dostupno = false;
                            }
                        }
                        if (dostupno)
                        {
                            smjer = 4;
                            zadnji_smjer = 4;
                            promjena_smjera = true;
                        }
                        // else if(smjer == 4)
                        // {
                        //     smjer = 0;
                        // }
                    }
            }
            if(promjena_smjera) break;
            //isprobaj sljedeci smjer
            // novi_smjer = novi_smjer % 4 + 1;
        }
    }
    napraviPomak(mapa);
}

void Ghost::update2(std::array<std::array<Sadrzaj, VISINA_MAPE>, SIRINA_MAPE>& mapa, Pacman pacman){
    //uzimamo kod od opcenite ali radimo razliku da smjerovi koji vode prema pacmanu dobe prednost
    //dio s promjenom smjera radimo dva puta, drugi put u slucaju da prvi put nismo nista nasli
    //prvi put uz standardna ogranicenja, pazimo da ne odemo u smjerovima koji ne vode k pakmanu

    bool promjena_smjera = false;
    int stari_smjer = smjer;
    //generirat random broj 1-4
    int novi_smjer;//rand() % 4 + 1;
    int pacman_smjer = pacman.dohvati_smjer();
    int target_x{};
    int target_y{};
    if(pojeden){
        target_x = origin.x;
        target_y = origin.y;
    }
    else if(!bjezi){
        switch(pacman_smjer){
            case 0:
                target_x = pacman.dohvati_poziciju().x;
                target_y = pacman.dohvati_poziciju().y; 
                break;
            case 1:
                target_x = pacman.dohvati_poziciju().x + 3 * VELICINA_POLJA;
                target_y = pacman.dohvati_poziciju().y; 
                break;
            case 2:
                target_x = pacman.dohvati_poziciju().x;
                target_y = pacman.dohvati_poziciju().y - 3 * VELICINA_POLJA; 
                break;
            case 3:
                target_x = pacman.dohvati_poziciju().x - 3 * VELICINA_POLJA;
                target_y = pacman.dohvati_poziciju().y; 
                break;
            case 4:
                target_x = pacman.dohvati_poziciju().x;
                target_y = pacman.dohvati_poziciju().y + 3 * VELICINA_POLJA; 
                break;
        }
    }
    else{
        target_x = VELICINA_POLJA * VISINA_MAPE;
        target_y = VELICINA_POLJA * SIRINA_MAPE;
    }

    for(novi_smjer = 4; novi_smjer > 0; novi_smjer--)
    {
        bool dostupno = true; //default
        // ako ne vodi pacmanu - idi dalje
        // ako je novi smjer lijevo ili desno
        if(izasao){
            if(novi_smjer % 2 == 1){
                if(pozicija.x == target_x) continue;
                if(pozicija.x < target_x && novi_smjer != 1) continue;
                if(pozicija.x > target_x && novi_smjer != 3) continue;
            }
            //ako je novi smjer gore ili dolje
            if(novi_smjer % 2 == 0){
                if(pozicija.y == target_y) continue;
                if(pozicija.y < target_y && novi_smjer != 4) continue;
                if(pozicija.y > target_y && novi_smjer != 2) continue;
            }
        }
        //ako je novi smjer vracanje u nazad - idi dalje
        if(!izasao && stari_smjer != 0 && (novi_smjer - stari_smjer + 2 ) % 4 == 0) continue;
        if(izasao && (novi_smjer - zadnji_smjer + 2 ) % 4 == 0) continue;
        //if(stari_smjer == 0 && (novi_smjer - zadnji_smjer + 2 ) % 4 == 0) continue;
        switch (novi_smjer){
            //desno
            case 1:
                if(pozicija.x + brzina <  VISINA_MAPE * VELICINA_POLJA - VELICINA_POLJA)
                {
                    if(mapa[(pozicija.x + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if(mapa[(pozicija.x + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA][(pozicija.y + VELICINA_POLJA - 1) / VELICINA_POLJA] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if (dostupno)
                    {
                        smjer = 1;
                        zadnji_smjer = 1;
                        promjena_smjera = true;
                    }
                    // else if(smjer == 1)
                    // {
                    //     smjer = 0;
                    // }
                }
                break;
            case 2:
                if(pozicija.y - brzina >  0)
                {
                    if(mapa[pozicija.x / VELICINA_POLJA][(pozicija.y - brzina) / VELICINA_POLJA] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if(mapa[(pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA][(pozicija.y - brzina) / VELICINA_POLJA] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if (dostupno)
                    {
                        smjer = 2;
                        zadnji_smjer = 2;
                        promjena_smjera = true;
                    }
                    // else if(smjer == 2)
                    // {
                    //     smjer = 0;
                    // }
                }
                break;
            case 3:
                if(pozicija.x - brzina >  0)
                {
                    if(mapa[(pozicija.x - brzina) / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if(mapa[(pozicija.x - brzina) / VELICINA_POLJA][(pozicija.y + VELICINA_POLJA - 1) / VELICINA_POLJA] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if (dostupno)
                    {
                        smjer = 3;
                        zadnji_smjer = 3;
                        promjena_smjera = true;
                    }
                    // else if(smjer == 3)
                    // {
                    //     smjer = 0;
                    // }
                }
                break;
            case 4:
                if(pozicija.y + brzina <  SIRINA_MAPE * VELICINA_POLJA - VELICINA_POLJA)
                {
                    //za dolje moramo provjerit i prolaz
                    if(mapa[(pozicija.x / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if(mapa[((pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if(izasao && !pojeden){
                        if(mapa[(pozicija.x / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Prolaz){
                            dostupno = false;
                        }
                        if(mapa[((pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Prolaz){
                            dostupno = false;
                        }
                    }
                    if (dostupno)
                    {
                        smjer = 4;
                        zadnji_smjer = 4;
                        promjena_smjera = true;
                    }
                }
        }
        //isprobaj sljedeci smjer
        //novi_smjer = (novi_smjer % 4) + 1;
        if(promjena_smjera) break;
    }

    //drugi krug, normalno(nece smetat oni koje smo vec provjerili jer je ista logika, isto ce ih odbit)
    if(smjer == 0 && izasao){
        //s tim brojem imamo for(cetri puta) broj se modulo okrece i sa case switch provjeravamo moze li otici tamo
        for(novi_smjer = 4; novi_smjer > 0; novi_smjer--)
        {
            bool dostupno = true; //default
            // if(izasao){
            //     if(novi_smjer % 2 == 1){
            //         if(pozicija.x >= target_x && novi_smjer != 1) continue;
            //         if(pozicija.x <= target_x && novi_smjer != 3) continue;
            //     }
            //     //ako je novi smjer gore ili dolje
            //     if(novi_smjer % 2 == 0){
            //         if(pozicija.y >= target_y && novi_smjer != 4) continue;
            //         if(pozicija.y <= target_y && novi_smjer != 2) continue;
            //     }
            // }
            //ako je novi smjer vracanje u nazad - idi dalje
            if((novi_smjer - zadnji_smjer + 2 ) % 4 == 0) continue;
            switch (novi_smjer){
                //desno
                case 1:
                    if(pozicija.x + brzina <  VISINA_MAPE * VELICINA_POLJA - VELICINA_POLJA)
                    {
                        if(mapa[(pozicija.x + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] == Sadrzaj::Zid){
                            dostupno = false;
                        }
                        if(mapa[(pozicija.x + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA][(pozicija.y + VELICINA_POLJA - 1) / VELICINA_POLJA] == Sadrzaj::Zid){
                            dostupno = false;
                        }
                        if (dostupno)
                        {
                            smjer = 1;
                            zadnji_smjer = 1;
                            promjena_smjera = true;
                        }
                        // else if(smjer == 1)
                        // {
                        //     smjer = 0;
                        // }
                    }
                    break;
                case 2:
                    if(pozicija.y - brzina >  0)
                    {
                        if(mapa[pozicija.x / VELICINA_POLJA][(pozicija.y - brzina) / VELICINA_POLJA] == Sadrzaj::Zid){
                            dostupno = false;
                        }
                        if(mapa[(pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA][(pozicija.y - brzina) / VELICINA_POLJA] == Sadrzaj::Zid){
                            dostupno = false;
                        }
                        if (dostupno)
                        {
                            smjer = 2;
                            zadnji_smjer = 2;
                            promjena_smjera = true;
                        }
                        // else if(smjer == 2)
                        // {
                        //     smjer = 0;
                        // }
                    }
                    break;
                case 3:
                    if(pozicija.x - brzina >  0)
                    {
                        if(mapa[(pozicija.x - brzina) / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] == Sadrzaj::Zid){
                            dostupno = false;
                        }
                        if(mapa[(pozicija.x - brzina) / VELICINA_POLJA][(pozicija.y + VELICINA_POLJA - 1) / VELICINA_POLJA] == Sadrzaj::Zid){
                            dostupno = false;
                        }
                        if (dostupno)
                        {
                            smjer = 3;
                            zadnji_smjer = 3;
                            promjena_smjera = true;
                        }
                        // else if(smjer == 3)
                        // {
                        //     smjer = 0;
                        // }
                    }
                    break;
                case 4:
                    if(pozicija.y + brzina <  SIRINA_MAPE * VELICINA_POLJA - VELICINA_POLJA)
                    {
                        //za dolje moramo provjerit i prolaz
                        if(mapa[(pozicija.x / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Zid){
                            dostupno = false;
                        }
                        if(mapa[((pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Zid){
                            dostupno = false;
                        }
                        if(izasao && !pojeden){
                            if(mapa[(pozicija.x / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Prolaz){
                                dostupno = false;
                            }
                            if(mapa[((pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Prolaz){
                                dostupno = false;
                            }
                        }
                        if (dostupno)
                        {
                            smjer = 4;
                            zadnji_smjer = 4;
                            promjena_smjera = true;
                        }
                        // else if(smjer == 4)
                        // {
                        //     smjer = 0;
                        // }
                    }
            }
            if(promjena_smjera) break;
            //isprobaj sljedeci smjer
            // novi_smjer = novi_smjer % 4 + 1;
        }
    }
    napraviPomak(mapa);
}

void Ghost::update3(std::array<std::array<Sadrzaj, VISINA_MAPE>, SIRINA_MAPE>& mapa, Pacman pacman){
    //uzimamo kod od opcenite ali radimo razliku da smjerovi koji vode prema pacmanu dobe prednost
    //dio s promjenom smjera radimo dva puta, drugi put u slucaju da prvi put nismo nista nasli
    //prvi put uz standardna ogranicenja, pazimo da ne odemo u smjerovima koji ne vode k pakmanu
    if(premaPacmanu){
        if((pozicija.x - pacman.dohvati_poziciju().x <= 3 * VELICINA_POLJA || pacman.dohvati_poziciju().x - pozicija.x <= 3 * VELICINA_POLJA)
        && (pozicija.y - pacman.dohvati_poziciju().y <= 3 * VELICINA_POLJA || pacman.dohvati_poziciju().y - pozicija.y <= 3 * VELICINA_POLJA))
        {
            premaPacmanu = false;
            if(smjer != 0) smjer = (smjer+1) % 4 + 1;
            zadnji_smjer = (zadnji_smjer+1) % 4 + 1;
        }
    }
    else
    {
        if(!((pozicija.x - pacman.dohvati_poziciju().x <= 7 * VELICINA_POLJA || pacman.dohvati_poziciju().x - pozicija.x <= 7 * VELICINA_POLJA)
        && (pozicija.y - pacman.dohvati_poziciju().y <= 7 * VELICINA_POLJA || pacman.dohvati_poziciju().y - pozicija.y <= 7 * VELICINA_POLJA)))
        {
            premaPacmanu = true;
            // if(smjer != 0) smjer = (smjer+1) % 4 + 1;
            // zadnji_smjer = (zadnji_smjer+1) % 4 + 1;
        }
    }
    bool promjena_smjera = false;
    int stari_smjer = smjer;
    int novi_smjer;
    int target_x{};
    int target_y{};
    bool blizu = false;
    if(pojeden){
        target_x = origin.x;
        target_y = origin.y;
    }
    else if(bjezi){
        target_x = 0;
        target_y = VELICINA_POLJA * SIRINA_MAPE;
    }
    else if(premaPacmanu){
        target_x = pacman.dohvati_poziciju().x;
        target_y = pacman.dohvati_poziciju().y;
    }
    else{
        target_x = 0;
        target_y = VELICINA_POLJA * SIRINA_MAPE;
    }


    for(novi_smjer = 4; novi_smjer > 0; novi_smjer--)
    {
        bool dostupno = true; //default
        // ako ne vodi pacmanu - idi dalje
        // ako je novi smjer lijevo ili desno
        if(izasao){
            if(novi_smjer % 2 == 1){
                if(pozicija.x == target_x) continue;
                if(pozicija.x < target_x && novi_smjer != 1) continue;
                if(pozicija.x > target_x && novi_smjer != 3) continue;
            }
            //ako je novi smjer gore ili dolje
            if(novi_smjer % 2 == 0){
                if(pozicija.y == target_y) continue;
                if(pozicija.y < target_y && novi_smjer != 4) continue;
                if(pozicija.y > target_y && novi_smjer != 2) continue;
            }
        }
        //ako je novi smjer vracanje u nazad - idi dalje
        if(!izasao && stari_smjer != 0 && (novi_smjer - stari_smjer + 2 ) % 4 == 0) continue;
        if(izasao && (novi_smjer - zadnji_smjer + 2 ) % 4 == 0) continue;
        switch (novi_smjer){
            //desno
            case 1:
                if(pozicija.x + brzina <  VISINA_MAPE * VELICINA_POLJA - VELICINA_POLJA)
                {
                    if(mapa[(pozicija.x + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if(mapa[(pozicija.x + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA][(pozicija.y + VELICINA_POLJA - 1) / VELICINA_POLJA] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if (dostupno)
                    {
                        smjer = 1;
                        zadnji_smjer = 1;
                        promjena_smjera = true;
                    }
                    // else if(smjer == 1)
                    // {
                    //     smjer = 0;
                    // }
                }
                break;
            case 2:
                if(pozicija.y - brzina >  0)
                {
                    if(mapa[pozicija.x / VELICINA_POLJA][(pozicija.y - brzina) / VELICINA_POLJA] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if(mapa[(pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA][(pozicija.y - brzina) / VELICINA_POLJA] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if (dostupno)
                    {
                        smjer = 2;
                        zadnji_smjer = 2;
                        promjena_smjera = true;
                    }
                    // else if(smjer == 2)
                    // {
                    //     smjer = 0;
                    // }
                }
                break;
            case 3:
                if(pozicija.x - brzina >  0)
                {
                    if(mapa[(pozicija.x - brzina) / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if(mapa[(pozicija.x - brzina) / VELICINA_POLJA][(pozicija.y + VELICINA_POLJA - 1) / VELICINA_POLJA] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if (dostupno)
                    {
                        smjer = 3;
                        zadnji_smjer = 3;
                        promjena_smjera = true;
                    }
                    // else if(smjer == 3)
                    // {
                    //     smjer = 0;
                    // }
                }
                break;
            case 4:
                if(pozicija.y + brzina <  SIRINA_MAPE * VELICINA_POLJA - VELICINA_POLJA)
                {
                    //za dolje moramo provjerit i prolaz
                    if(mapa[(pozicija.x / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if(mapa[((pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if(izasao && !pojeden){
                        if(mapa[(pozicija.x / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Prolaz){
                            dostupno = false;
                        }
                        if(mapa[((pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Prolaz){
                            dostupno = false;
                        }
                    }
                    if (dostupno)
                    {
                        smjer = 4;
                        zadnji_smjer = 4;
                        promjena_smjera = true;
                    }
                }
        }
        //isprobaj sljedeci smjer
        //novi_smjer = (novi_smjer % 4) + 1;
        if(promjena_smjera) break;
    }

    //drugi krug, provjeravamo one koje nismo provjerili u proslom krugu(da ne zapne)
    if(smjer == 0 && izasao){
        //s tim brojem imamo for(cetri puta) broj se modulo okrece i sa case switch provjeravamo moze li otici tamo
        for(novi_smjer = 4; novi_smjer > 0; novi_smjer--)
        {
            bool dostupno = true; //default
            // if(izasao){
            //     if(novi_smjer % 2 == 1){
            //         if(pozicija.x >= target_x && novi_smjer != 1) continue;
            //         if(pozicija.x <= target_x && novi_smjer != 3) continue;
            //     }
            //     //ako je novi smjer gore ili dolje
            //     if(novi_smjer % 2 == 0){
            //         if(pozicija.y >= target_y && novi_smjer != 4) continue;
            //         if(pozicija.y <= target_y && novi_smjer != 2) continue;
            //     }
            // }
            //ako je novi smjer vracanje u nazad - idi dalje
            if((novi_smjer - zadnji_smjer + 2 ) % 4 == 0) continue;
            switch (novi_smjer){
                //desno
                case 1:
                    if(pozicija.x + brzina <  VISINA_MAPE * VELICINA_POLJA - VELICINA_POLJA)
                    {
                        if(mapa[(pozicija.x + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] == Sadrzaj::Zid){
                            dostupno = false;
                        }
                        if(mapa[(pozicija.x + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA][(pozicija.y + VELICINA_POLJA - 1) / VELICINA_POLJA] == Sadrzaj::Zid){
                            dostupno = false;
                        }
                        if (dostupno)
                        {
                            smjer = 1;
                            zadnji_smjer = 1;
                            promjena_smjera = true;
                        }
                        // else if(smjer == 1)
                        // {
                        //     smjer = 0;
                        // }
                    }
                    break;
                case 2:
                    if(pozicija.y - brzina >  0)
                    {
                        if(mapa[pozicija.x / VELICINA_POLJA][(pozicija.y - brzina) / VELICINA_POLJA] == Sadrzaj::Zid){
                            dostupno = false;
                        }
                        if(mapa[(pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA][(pozicija.y - brzina) / VELICINA_POLJA] == Sadrzaj::Zid){
                            dostupno = false;
                        }
                        if (dostupno)
                        {
                            smjer = 2;
                            zadnji_smjer = 2;
                            promjena_smjera = true;
                        }
                        // else if(smjer == 2)
                        // {
                        //     smjer = 0;
                        // }
                    }
                    break;
                case 3:
                    if(pozicija.x - brzina >  0)
                    {
                        if(mapa[(pozicija.x - brzina) / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] == Sadrzaj::Zid){
                            dostupno = false;
                        }
                        if(mapa[(pozicija.x - brzina) / VELICINA_POLJA][(pozicija.y + VELICINA_POLJA - 1) / VELICINA_POLJA] == Sadrzaj::Zid){
                            dostupno = false;
                        }
                        if (dostupno)
                        {
                            smjer = 3;
                            zadnji_smjer = 3;
                            promjena_smjera = true;
                        }
                        // else if(smjer == 3)
                        // {
                        //     smjer = 0;
                        // }
                    }
                    break;
                case 4:
                    if(pozicija.y + brzina <  SIRINA_MAPE * VELICINA_POLJA - VELICINA_POLJA)
                    {
                        //za dolje moramo provjerit i prolaz
                        if(mapa[(pozicija.x / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Zid){
                            dostupno = false;
                        }
                        if(mapa[((pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Zid){
                            dostupno = false;
                        }
                        if(izasao && !pojeden){
                            if(mapa[(pozicija.x / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Prolaz){
                                dostupno = false;
                            }
                            if(mapa[((pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Prolaz){
                                dostupno = false;
                            }
                        }
                        if (dostupno)
                        {
                            smjer = 4;
                            zadnji_smjer = 4;
                            promjena_smjera = true;
                        }
                        // else if(smjer == 4)
                        // {
                        //     smjer = 0;
                        // }
                    }
            }
            if(promjena_smjera) break;
            //isprobaj sljedeci smjer
            // novi_smjer = novi_smjer % 4 + 1;
        }
    }
    napraviPomak(mapa);
}

void Ghost::update4(std::array<std::array<Sadrzaj, VISINA_MAPE>, SIRINA_MAPE>& mapa, Pacman pacman, Ghost crveni){
    //uzimamo kod od opcenite ali radimo razliku da smjerovi koji vode prema pacmanu dobe prednost
    //dio s promjenom smjera radimo dva puta, drugi put u slucaju da prvi put nismo nista nasli
    //prvi put uz standardna ogranicenja, pazimo da ne odemo u smjerovima koji ne vode k pakmanu

    bool promjena_smjera = false;
    int stari_smjer = smjer;
    //generirat random broj 1-4
    int novi_smjer;//rand() % 4 + 1;
    int pacman_smjer = pacman.dohvati_smjer();
    int target_x{};
    int target_y{};
    if(pojeden){
        target_x = origin.x;
        target_y = origin.y;
    }
    else if(!bjezi){
        //ovdje stavi logiku
        target_x = pacman.dohvati_poziciju().x - 2 * (crveni.dohvati_poziciju().x - pacman.dohvati_poziciju().x);
        target_y = pacman.dohvati_poziciju().y - 2 * (crveni.dohvati_poziciju().y - pacman.dohvati_poziciju().y);
    }
    else{
        target_x = 0;
        target_y = 0;
    }

    for(novi_smjer = 4; novi_smjer > 0; novi_smjer--)
    {
        bool dostupno = true; //default
        // ako ne vodi pacmanu - idi dalje
        // ako je novi smjer lijevo ili desno
        if(izasao){
            if(novi_smjer % 2 == 1){
                if(pozicija.x == target_x) continue;
                if(pozicija.x < target_x && novi_smjer != 1) continue;
                if(pozicija.x > target_x && novi_smjer != 3) continue;
            }
            //ako je novi smjer gore ili dolje
            if(novi_smjer % 2 == 0){
                if(pozicija.y == target_y) continue;
                if(pozicija.y < target_y && novi_smjer != 4) continue;
                if(pozicija.y > target_y && novi_smjer != 2) continue;
            }
        }
        //ako je novi smjer vracanje u nazad - idi dalje
        if(!izasao && stari_smjer != 0 && (novi_smjer - stari_smjer + 2 ) % 4 == 0) continue;
        if(izasao && (novi_smjer - zadnji_smjer + 2 ) % 4 == 0) continue;
        //if(stari_smjer == 0 && (novi_smjer - zadnji_smjer + 2 ) % 4 == 0) continue;
        switch (novi_smjer){
            //desno
            case 1:
                if(pozicija.x + brzina <  VISINA_MAPE * VELICINA_POLJA - VELICINA_POLJA)
                {
                    if(mapa[(pozicija.x + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if(mapa[(pozicija.x + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA][(pozicija.y + VELICINA_POLJA - 1) / VELICINA_POLJA] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if (dostupno)
                    {
                        smjer = 1;
                        zadnji_smjer = 1;
                        promjena_smjera = true;
                    }
                    // else if(smjer == 1)
                    // {
                    //     smjer = 0;
                    // }
                }
                break;
            case 2:
                if(pozicija.y - brzina >  0)
                {
                    if(mapa[pozicija.x / VELICINA_POLJA][(pozicija.y - brzina) / VELICINA_POLJA] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if(mapa[(pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA][(pozicija.y - brzina) / VELICINA_POLJA] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if (dostupno)
                    {
                        smjer = 2;
                        zadnji_smjer = 2;
                        promjena_smjera = true;
                    }
                    // else if(smjer == 2)
                    // {
                    //     smjer = 0;
                    // }
                }
                break;
            case 3:
                if(pozicija.x - brzina >  0)
                {
                    if(mapa[(pozicija.x - brzina) / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if(mapa[(pozicija.x - brzina) / VELICINA_POLJA][(pozicija.y + VELICINA_POLJA - 1) / VELICINA_POLJA] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if (dostupno)
                    {
                        smjer = 3;
                        zadnji_smjer = 3;
                        promjena_smjera = true;
                    }
                    // else if(smjer == 3)
                    // {
                    //     smjer = 0;
                    // }
                }
                break;
            case 4:
                if(pozicija.y + brzina <  SIRINA_MAPE * VELICINA_POLJA - VELICINA_POLJA)
                {
                    //za dolje moramo provjerit i prolaz
                    if(mapa[(pozicija.x / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if(mapa[((pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Zid){
                        dostupno = false;
                    }
                    if(izasao && !pojeden){
                        if(mapa[(pozicija.x / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Prolaz){
                            dostupno = false;
                        }
                        if(mapa[((pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Prolaz){
                            dostupno = false;
                        }
                    }
                    if (dostupno)
                    {
                        smjer = 4;
                        zadnji_smjer = 4;
                        promjena_smjera = true;
                    }
                }
        }
        //isprobaj sljedeci smjer
        //novi_smjer = (novi_smjer % 4) + 1;
        if(promjena_smjera) break;
    }

    //drugi krug, normalno(nece smetat oni koje smo vec provjerili jer je ista logika, isto ce ih odbit)
    if(smjer == 0 && izasao){
        //s tim brojem imamo for(cetri puta) broj se modulo okrece i sa case switch provjeravamo moze li otici tamo
        for(novi_smjer = 4; novi_smjer > 0; novi_smjer--)
        {
            bool dostupno = true; //default
            // if(izasao){
            //     if(novi_smjer % 2 == 1){
            //         if(pozicija.x >= target_x && novi_smjer != 1) continue;
            //         if(pozicija.x <= target_x && novi_smjer != 3) continue;
            //     }
            //     //ako je novi smjer gore ili dolje
            //     if(novi_smjer % 2 == 0){
            //         if(pozicija.y >= target_y && novi_smjer != 4) continue;
            //         if(pozicija.y <= target_y && novi_smjer != 2) continue;
            //     }
            // }
            //ako je novi smjer vracanje u nazad - idi dalje
            if((novi_smjer - zadnji_smjer + 2 ) % 4 == 0) continue;
            switch (novi_smjer){
                //desno
                case 1:
                    if(pozicija.x + brzina <  VISINA_MAPE * VELICINA_POLJA - VELICINA_POLJA)
                    {
                        if(mapa[(pozicija.x + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] == Sadrzaj::Zid){
                            dostupno = false;
                        }
                        if(mapa[(pozicija.x + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA][(pozicija.y + VELICINA_POLJA - 1) / VELICINA_POLJA] == Sadrzaj::Zid){
                            dostupno = false;
                        }
                        if (dostupno)
                        {
                            smjer = 1;
                            zadnji_smjer = 1;
                            promjena_smjera = true;
                        }
                        // else if(smjer == 1)
                        // {
                        //     smjer = 0;
                        // }
                    }
                    break;
                case 2:
                    if(pozicija.y - brzina >  0)
                    {
                        if(mapa[pozicija.x / VELICINA_POLJA][(pozicija.y - brzina) / VELICINA_POLJA] == Sadrzaj::Zid){
                            dostupno = false;
                        }
                        if(mapa[(pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA][(pozicija.y - brzina) / VELICINA_POLJA] == Sadrzaj::Zid){
                            dostupno = false;
                        }
                        if (dostupno)
                        {
                            smjer = 2;
                            zadnji_smjer = 2;
                            promjena_smjera = true;
                        }
                        // else if(smjer == 2)
                        // {
                        //     smjer = 0;
                        // }
                    }
                    break;
                case 3:
                    if(pozicija.x - brzina >  0)
                    {
                        if(mapa[(pozicija.x - brzina) / VELICINA_POLJA][pozicija.y / VELICINA_POLJA] == Sadrzaj::Zid){
                            dostupno = false;
                        }
                        if(mapa[(pozicija.x - brzina) / VELICINA_POLJA][(pozicija.y + VELICINA_POLJA - 1) / VELICINA_POLJA] == Sadrzaj::Zid){
                            dostupno = false;
                        }
                        if (dostupno)
                        {
                            smjer = 3;
                            zadnji_smjer = 3;
                            promjena_smjera = true;
                        }
                        // else if(smjer == 3)
                        // {
                        //     smjer = 0;
                        // }
                    }
                    break;
                case 4:
                    if(pozicija.y + brzina <  SIRINA_MAPE * VELICINA_POLJA - VELICINA_POLJA)
                    {
                        //za dolje moramo provjerit i prolaz
                        if(mapa[(pozicija.x / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Zid){
                            dostupno = false;
                        }
                        if(mapa[((pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Zid){
                            dostupno = false;
                        }
                        if(izasao && !pojeden){
                            if(mapa[(pozicija.x / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Prolaz){
                                dostupno = false;
                            }
                            if(mapa[((pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA)][((pozicija.y + brzina + VELICINA_POLJA - 1) / VELICINA_POLJA)] == Sadrzaj::Prolaz){
                                dostupno = false;
                            }
                        }
                        if (dostupno)
                        {
                            smjer = 4;
                            zadnji_smjer = 4;
                            promjena_smjera = true;
                        }
                        // else if(smjer == 4)
                        // {
                        //     smjer = 0;
                        // }
                    }
            }
            if(promjena_smjera) break;
            //isprobaj sljedeci smjer
            // novi_smjer = novi_smjer % 4 + 1;
        }
    }
    napraviPomak(mapa);
}