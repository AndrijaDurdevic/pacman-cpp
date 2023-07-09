#pragma once

enum Sadrzaj
{
	Prolaz,
	Prazno,
	Turbo,
	Hrana,
	Zid
};

struct Pozicija
{
	int x;
	int y;

	bool operator==(const Pozicija& pozicija)
	{
		return this->x == pozicija.x && this->y == pozicija.y;
	}
};

constexpr unsigned int SIRINA_MAPE = 23;
constexpr unsigned int VISINA_MAPE = 21;
constexpr unsigned int VELICINA_POLJA = 16;
constexpr unsigned int VISINA_FONTA = 16;

//int HIGH_SCORE;