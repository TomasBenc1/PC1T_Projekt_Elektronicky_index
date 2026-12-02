#pragma once

//structura pro uchovani informaci o predmetu
struct Predmet
{
	char zkratka[10]; // textový řetězec pro zkratku předmětu
	char nazev[50]; // textový řetězec pro název předmětu
	bool vybran; // boolean hodnota, která určuje, zda je předmět vybraný pro správu
};

// struktura pro uchovani informaci o studentovi
struct StudentZaznam
{
	char zkratkaPredmetu[10]; 
	int id;
	char jmeno[50];
	float bodyCviceni;
	float bodyTesty;
	float bodyZkouska;
};

inline constexpr int MAX_PREDMETU = 20;
inline constexpr int MAX_STUDENTU = 100;
extern char povolenePredmety[MAX_PREDMETU][10];
extern int pocetPovolenychPredmetu;
extern char aktualniUzivatel[50];

extern bool uzivatelPrihlasen;

bool maUzivatelPovoleni(const char* zkratka);

bool Prihlaseni();

char VypocetZnamky(int PocetBodu);

int zobrazeniPredmetu();

bool jePredmetVybran(Predmet predmety[], int pocetPredmetu, const char* zkratka);

bool nacteniDatabaze(Predmet seznamPredmetu[], int& pocetPredmetu, StudentZaznam seznamStudentu[], int& pocetStudentu);

// Funkce pro volbu předmětů, které chce uživatel spravovat
void volbaPredmetu(Predmet predmety[], int pocetPredmetu);

void ulozDatabazi(Predmet predmety[], int pocetPredmetu, StudentZaznam studenti[], int pocetStudentu);

void pridatStudenta(Predmet predmety[], int pocetPredmetu, StudentZaznam studenti[], int& pocetStudentu);

void smazatStudenta(Predmet predmety[], int pocetPredmetu, StudentZaznam studenti[], int& pocetStudentu);

void zadavaniBodu(Predmet predmety[], int pocetPredmetu, StudentZaznam studenti[], int pocetStudentu);

void vypisDatabaze(Predmet predmety[], int pocetPredmetu, StudentZaznam studenti[], int pocetStudentu);

void vyberPredmetuPoPrihlaseni(Predmet seznamPredmetu[], int pocetPredmetu);

void ulozVybranePredmety(const Predmet predmety[], int pocetPredmetu);