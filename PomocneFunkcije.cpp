#include <array>
#include <string>
#include <SFML/Graphics.hpp>
#include <sstream>
#include <iomanip>

#include "PomocneFunkcije.h"

std::array<std::array<Sadrzaj, VISINA_MAPE>, SIRINA_MAPE> procesiraj_skicu(const std::array<std::string, VISINA_MAPE>& skica_mape, Pacman& pacman, std::array<Pozicija, 4>& pozicije_duhova)
{
    std::array<std::array<Sadrzaj, VISINA_MAPE>, SIRINA_MAPE> popunjena_mapa{};

    for(int a = 0; a < VISINA_MAPE ; a++){
        for(int b = 0; b < SIRINA_MAPE; b++){
            //defolt
            popunjena_mapa[b][a] = Sadrzaj::Prazno;

            switch(skica_mape[a][b])
            {
                case '#':
                {
                    popunjena_mapa[b][a] = Sadrzaj::Zid;
                    break;
                }
                case '=':
                {
                    popunjena_mapa[b][a] = Sadrzaj::Prolaz;
                    break;
                }
                case '.':
                {
                    popunjena_mapa[b][a] = Sadrzaj::Hrana;
                    break;
                }
				//crveni duh
				case '0':
				{
                    // std::array<Ghost, 4> duh = duhovi.getGhosts();
                    // duh[0].postavi_poziciju(VELICINA_POLJA * b, VELICINA_POLJA * a);
                    pozicije_duhova[0].x = VELICINA_POLJA * b;
                    pozicije_duhova[0].y = VELICINA_POLJA * a;

					break;
				}
				//rozi duh
				case '1':
				{
                    // std::array<Ghost, 4> duh = duhovi.getGhosts();
                    // duh[1].postavi_poziciju(VELICINA_POLJA * b, VELICINA_POLJA * a);
                    pozicije_duhova[1].x = VELICINA_POLJA * b;
                    pozicije_duhova[1].y = VELICINA_POLJA * a;

					break;
				}
				//plavi duh
				case '2':
				{   
                    // std::array<Ghost, 4> duh = duhovi.getGhosts();
                    // duh[2].postavi_poziciju(VELICINA_POLJA * b, VELICINA_POLJA * a);
                    pozicije_duhova[2].x = VELICINA_POLJA * b;
                    pozicije_duhova[2].y = VELICINA_POLJA * a;

					break;
				}
				//narancasti duh
				case '3':
				{
                    // std::array<Ghost, 4> duh = duhovi.getGhosts();
                    // duh[3].postavi_poziciju(VELICINA_POLJA * b, VELICINA_POLJA * a);
                    pozicije_duhova[3].x = VELICINA_POLJA * b;
                    pozicije_duhova[3].y = VELICINA_POLJA * a;

					break;
				}
                case 'P':
                {
                    //on nije dio mape
                    pacman.postavi_poziciju(VELICINA_POLJA * b, VELICINA_POLJA * a);
                    break;
                }
                case 'o':
                {
                    popunjena_mapa[b][a] = Sadrzaj::Turbo;
                    break;
                }
            }
        }
    }
    return popunjena_mapa;
}

void nacrtaj_mapu(const std::array<std::array<Sadrzaj, VISINA_MAPE>, SIRINA_MAPE>& mapa, sf::RenderWindow& prozor)
{
    sf::Sprite sprite;

	static sf::Texture texture;
	if (texture.getSize().x == 0) texture.loadFromFile("Map" + std::to_string(VELICINA_POLJA) + ".png");
    
    sprite.setTexture(texture);

    for(int a = 0; a < SIRINA_MAPE; a++)
    {
        for(int b = 0; b < VISINA_MAPE; b++)
        {
            sprite.setPosition(static_cast<float>(VELICINA_POLJA * a), static_cast<float>(VELICINA_POLJA * b));

            switch(mapa[a][b])
            {
                case Sadrzaj::Prolaz:
                {
                    sprite.setTextureRect(sf::IntRect(2 * VELICINA_POLJA, VELICINA_POLJA, VELICINA_POLJA, VELICINA_POLJA));
                    prozor.draw(sprite);
                    break;
                }
                case Sadrzaj::Turbo:
                {
                    sprite.setTextureRect(sf::IntRect(VELICINA_POLJA, VELICINA_POLJA, VELICINA_POLJA, VELICINA_POLJA));
                    prozor.draw(sprite);
                    break;
                }
                case Sadrzaj::Hrana:
                {
                    sprite.setTextureRect(sf::IntRect(0, VELICINA_POLJA, VELICINA_POLJA, VELICINA_POLJA));
                    prozor.draw(sprite);
                    break;
                }
                case Sadrzaj::Zid:
                {
                    //trebamo provjerit vrstu zida
                    bool gore = 0;
                    bool dolje = 0;
                    bool lijevo = 0;
                    bool desno = 0;

                    if(a > 0)
                    {
                        if(mapa[a-1][b] == Sadrzaj::Zid ){
                            lijevo = 1;
                        }
                    }
                    else
                    {
                        lijevo = 1;
                    }

                    if(b > 0)
                    {
                        if(mapa[a][b-1] == Sadrzaj::Zid ){
                            gore = 1;
                        }
                    }

                    if(a + 1 < SIRINA_MAPE)
                    {
                        if(mapa[a+1][b] == Sadrzaj::Zid ){
                            desno = 1;
                        }
                    }
                    else
                    {
                        desno = 1;
                    }

                    if(b + 1 < VISINA_MAPE)
                    {
                        if(mapa[a][b+1] == Sadrzaj::Zid ){
                            dolje = 1;
                        }
                    }

                    sprite.setTextureRect(sf::IntRect(VELICINA_POLJA * (dolje + 2 * (lijevo + 2 * (desno + 2 * gore))), 0, VELICINA_POLJA, VELICINA_POLJA));
                    prozor.draw(sprite);
                }
            }
        }
    }
}

bool pobjeda(const std::array<std::array<Sadrzaj, VISINA_MAPE>, SIRINA_MAPE>& mapa){
    bool pobjedio = true;
    for(int i = 0; i < SIRINA_MAPE; i++){
        for(int j = 0; j < VISINA_MAPE; j++){
            if(mapa[i][j] == Sadrzaj::Hrana){
                pobjedio = false;
                break;
            }
        }
        if(!pobjedio) break;
    }
    return pobjedio;
}

void ispisPobjeda(sf::RenderWindow& prozor){
    static sf::Font font;
    if (font.getInfo().family.empty()) font.loadFromFile("INVASION2000.TTF");
    sf::Text victory;
    victory.setFont(font);
    std::string text = "  Victory!\nNext level?";
    victory.setString(text);
    victory.setCharacterSize(25);
    //zivoti.setStyle(sf::Text::Bold);
    victory.setFillColor(sf::Color::White);
    //zivoti.setOutlineColor(sf::Color::Black);
    //zivoti.setOutlineThickness(4);
    victory.setPosition(VELICINA_POLJA * (SIRINA_MAPE / 2 - 4), VELICINA_POLJA * (VISINA_MAPE / 2 - 2));
    prozor.draw(victory);
}

void ispisTryAgain(sf::RenderWindow& prozor){
    static sf::Font font;
    if (font.getInfo().family.empty()) font.loadFromFile("INVASION2000.TTF");
    sf::Text victory;
    victory.setFont(font);
    std::string text = "Try again?";
    victory.setString(text);
    victory.setCharacterSize(25);
    victory.setFillColor(sf::Color::White);
    victory.setPosition(VELICINA_POLJA * (SIRINA_MAPE / 2 - 3), VELICINA_POLJA * (VISINA_MAPE / 2 - 2));
    prozor.draw(victory);
}

void ispisGameOver(sf::RenderWindow& prozor){
    static sf::Font font;
    if (font.getInfo().family.empty()) font.loadFromFile("INVASION2000.TTF");
    sf::Text victory;
    victory.setFont(font);
    std::string text = "GAME OVER";
    victory.setString(text);
    victory.setCharacterSize(35);
    victory.setFillColor(sf::Color::White);
    victory.setPosition(VELICINA_POLJA * (SIRINA_MAPE / 2 - 6), VELICINA_POLJA * (VISINA_MAPE / 2 - 3));
    prozor.draw(victory);
}

void ispisPocetak(sf::RenderWindow& prozor){
        static sf::Font font;
        if (font.getInfo().family.empty()) font.loadFromFile("INVASION2000.TTF");
        sf::Text pacman;
        pacman.setFont(font);
        std::string text = "PAC\nMAN";
        pacman.setString(text);
        pacman.setCharacterSize(120);
        pacman.setFillColor(sf::Color::White);
        pacman.setPosition(VELICINA_POLJA * 3,0);
        prozor.draw(pacman);
}

void ispisZivoti(sf::RenderWindow& prozor, int br_zivota){
        static sf::Font font;
        if (font.getInfo().family.empty()) font.loadFromFile("INVASION2000.TTF");
        sf::Text zivoti;
        zivoti.setFont(font);
        std::ostringstream oss;
        oss << "LIVES: " << br_zivota - 1;
        std::string text = oss.str();
        zivoti.setString(text);
        zivoti.setCharacterSize(13);
        zivoti.setFillColor(sf::Color::White);
        zivoti.setPosition(VELICINA_POLJA + 5, VISINA_MAPE * VELICINA_POLJA - 5);
        prozor.draw(zivoti);
}

void ispisHighScore(sf::RenderWindow& prozor, int HIGH_SCORE){
        static sf::Font font;
        if (font.getInfo().family.empty()) font.loadFromFile("INVASION2000.TTF");
        sf::Text zivoti;
        zivoti.setFont(font);
        std::ostringstream oss;
        oss << "SCORE: " << std::setw(6) << std::setfill('0') << HIGH_SCORE;
        std::string text = oss.str();
        zivoti.setString(text);
        zivoti.setCharacterSize(13);
        zivoti.setFillColor(sf::Color::White);
        zivoti.setPosition(VELICINA_POLJA * (SIRINA_MAPE - 8), VISINA_MAPE * VELICINA_POLJA - 5);
        prozor.draw(zivoti);
}