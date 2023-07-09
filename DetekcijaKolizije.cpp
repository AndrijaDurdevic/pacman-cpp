#include <array>
#include <cmath>

#include "DetekcijaKolizije.h"


bool kolizija(Pozicija prva_pozicija, Pozicija druga_pozicija){
    //jesu li gore desno iste?
    if(prva_pozicija.x / VELICINA_POLJA == druga_pozicija.x / VELICINA_POLJA && prva_pozicija.y / VELICINA_POLJA == druga_pozicija.y / VELICINA_POLJA){
        return true;
    }

    //provjeravamo sjece li druga neke pozicije na kojima moze biti prva
    if((prva_pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA == druga_pozicija.x / VELICINA_POLJA && prva_pozicija.y / VELICINA_POLJA == druga_pozicija.y / VELICINA_POLJA){
        return true;
    }
    if(prva_pozicija.x / VELICINA_POLJA == druga_pozicija.x / VELICINA_POLJA && (prva_pozicija.y + VELICINA_POLJA - 1) / VELICINA_POLJA == druga_pozicija.y / VELICINA_POLJA){
        return true;
    }
    if((prva_pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA == druga_pozicija.x / VELICINA_POLJA && (prva_pozicija.y + VELICINA_POLJA - 1) / VELICINA_POLJA == druga_pozicija.y / VELICINA_POLJA){
        return true;
    }
    //simetricno za drugu
    if((druga_pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA == prva_pozicija.x / VELICINA_POLJA && druga_pozicija.y / VELICINA_POLJA == prva_pozicija.y / VELICINA_POLJA){
        return true;
    }
    if(druga_pozicija.x / VELICINA_POLJA == prva_pozicija.x / VELICINA_POLJA && (druga_pozicija.y + VELICINA_POLJA - 1) / VELICINA_POLJA == prva_pozicija.y / VELICINA_POLJA){
        return true;
    }
    if((druga_pozicija.x + VELICINA_POLJA - 1) / VELICINA_POLJA == prva_pozicija.x / VELICINA_POLJA && (druga_pozicija.y + VELICINA_POLJA - 1) / VELICINA_POLJA == prva_pozicija.y / VELICINA_POLJA){
        return true;
    }

    return false;
}