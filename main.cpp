#include <array>
#include <chrono>
#include <ctime>
#include <SFML/Graphics.hpp>
#include <string>
#include <sstream>

#include "Pacman.h"
#include "Global.h"
#include "PomocneFunkcije.h"
#include "GhostManager.h"


int main()
{
    const std::array<std::string, VISINA_MAPE> skica_mape = {
		" ##################### ",
		" #.........#.........# ",
		" #o##.####.#.####.##o# ",
		" #...................# ",
		" #.##.#.#######.#.##.# ",
		" #....#....#....#....# ",
		" ####.#### # ####.#### ",
		"    #.#    0    #.#    ",
		"#####.# ###=### #.#####",
		"     .  #01 23#  .     ",
		"#####.# ####### #.#####",
		"    #.#         #.#    ",
		" ####.# ####### #.#### ",
		" #.........#.........# ",
		" #.##.####.#.####.##.# ",
		" #o.#......P......#.o# ",
		" ##.#.#.#######.#.#.## ",
		" #....#....#....#....# ",
		" #.#######.#.#######.# ",
		" #...................# ",
		" ##################### "
	};
    
    std::array<std::array<Sadrzaj, VISINA_MAPE>, SIRINA_MAPE> mapa{};

    sf::Event event;
    sf::Clock clock;
    sf::Clock timer; //za bjezanje duhova

	sf::RenderWindow prozor(sf::VideoMode((VELICINA_POLJA * SIRINA_MAPE)*2, (VISINA_FONTA + VELICINA_POLJA * VISINA_MAPE)*2), "Pac-Man", sf::Style::Close);
    //Resizing the window.
	prozor.setView(sf::View(sf::FloatRect(0, 0, VELICINA_POLJA * SIRINA_MAPE, VISINA_FONTA + VELICINA_POLJA * VISINA_MAPE)));

    Pacman pacman;
    Ghost duh(0);
    std::array<Pozicija, 4> pozicije_duhova;

    mapa = procesiraj_skicu(skica_mape, pacman, pozicije_duhova);
    GhostManager duhovi(pozicije_duhova);

    duhovi.resetGhosts(pozicije_duhova);

    int HIGH_SCORE = 0;
    int br_zivota = 3;
    float brzina_ovjezavanja = 40;
    int scatter = 15;
    bool pocetak = true;
    bool bijeg = false;

    while(1 == prozor.isOpen()){
        while (prozor.pollEvent(event)) if (event.type == sf::Event::Closed) return 0;
        if(br_zivota == 0) break;
        sf::Time elapsed = clock.restart();
        sf::Time frameTime = sf::seconds(1.0f / brzina_ovjezavanja);
        if (elapsed < frameTime) {
            sf::sleep(frameTime - elapsed);
        }
        prozor.clear();
        if(pocetak){
            ispisPocetak(prozor);
            prozor.display();
            while (1) {
                if (prozor.pollEvent(event) && event.type == sf::Event::Closed) return 0;
                if (1 == sf::Keyboard::isKeyPressed(sf::Keyboard::Return))
                {
                    pocetak = false;
                    break;
                }
            }
            continue;
        }
        if(pacman.update(mapa, HIGH_SCORE)){
            duhovi.bjeziMode(true);
            bijeg = true;
            timer.restart();
        }
        duhovi.update(mapa, pacman);
        //duh.update(mapa);
        bool kolizija = duhovi.isCollision(pacman, HIGH_SCORE);
        if(!pobjeda(mapa) && !kolizija){
            nacrtaj_mapu(mapa, prozor);
            //duh.draw(prozor);
            duhovi.drawGhosts(prozor);
        }
        pacman.draw(prozor);
        if(pobjeda(mapa)) ispisPobjeda(prozor);
        if(kolizija){
            if(--br_zivota == 0){
                ispisGameOver(prozor);
            }
            else
                ispisTryAgain(prozor);
        }
        if(br_zivota > 0)ispisZivoti(prozor, br_zivota);
        ispisHighScore(prozor, HIGH_SCORE);
        prozor.display();
        if (bijeg && timer.getElapsedTime().asSeconds() >= scatter-2) {
            duhovi.blinkMode();
        }
        if (bijeg && timer.getElapsedTime().asSeconds() >= scatter) {
            duhovi.bjeziMode(false);
            bijeg = false;
        }
        if (kolizija) {
            while (1) {
                if (prozor.pollEvent(event) && event.type == sf::Event::Closed) return 0;
                if (1 == sf::Keyboard::isKeyPressed(sf::Keyboard::Return))
                {
                    mapa = procesiraj_skicu(skica_mape, pacman, pozicije_duhova);
                    duhovi.resetGhosts(pozicije_duhova);
                    pacman.init();
                    break;
                }
            }
            continue;
        }
        if(pobjeda(mapa)){
            brzina_ovjezavanja += 20;
            if(scatter > 3) scatter -= 3;
            while(1){
                if (prozor.pollEvent(event) && event.type == sf::Event::Closed) return 0;
                if (1 == sf::Keyboard::isKeyPressed(sf::Keyboard::Return))
                {
                    mapa = procesiraj_skicu(skica_mape, pacman, pozicije_duhova);
                    duhovi.resetGhosts(pozicije_duhova);
                    pacman.init();
                    break;
                }
            }
        }
    }
    return 0;
}   