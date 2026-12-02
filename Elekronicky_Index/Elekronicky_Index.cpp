// Elekronicky_Index.cpp: Definuje vstupní bod pro aplikaci.
//

#include "Elekronicky_Index.h"
#include <String.h>
#include <fstream>
#include "Funkce.h"

using namespace std;

int main()
{
	// pokud uzivatel zada spatn heslo, tak se vypise neplatne prihlaseni a znovu se vyzve k prihlaseni
	while (!Prihlaseni())
	{
		printf("Neplatne prihlaseni, zkuste to znovu.\n");
	}

	Predmet seznamPredmetu[MAX_PREDMETU]; // pole pro uchovani informaci o predmetech
	int pocetPredmetu = 0; // pocet predmetu v databazi

	StudentZaznam seznamStudentu[MAX_STUDENTU]; // pole pro uchovani informaci o studentech
	int pocetStudentu = 0; // pocet studentu v databazi
	
	// nacteni databaze
	nacteniDatabaze(seznamPredmetu, pocetPredmetu, seznamStudentu, pocetStudentu);
	// Nastaveni vybraných předmětů podle povolených předmětů
	vyberPredmetuPoPrihlaseni(seznamPredmetu,pocetPredmetu);

	// Hlavní smyčka programu, dokud je uživatel přihlášen
	while (uzivatelPrihlasen)
	{
		//old.
		//vypis databaze kontrola
		//vypisDatabaze(seznamPredmetu, pocetPredmetu, seznamStudentu, pocetStudentu);

		// uzivatelske menu
		printf("\n---------------- HLAVNI MENU ----------------\n");
		printf("1. Zadat / upravit body studenta \n");
		printf("2. Prehled znamek ve vybranych predmetech \n");
		printf("3. Pridat studenta do predmetu \n");
		printf("4. Smazat studenta z predmetu\n");
		printf("s. Ulozit zmeny do databaze (Ukol 5)\n");
		printf("q. Odhlasit se\n");
		printf("---------------------------------------------\n");
		printf("Vase volba: ");

		char volba; // promenna pro uchovani volby uzivatele
		scanf_s(" %c", &volba, 1); // ziskání volby od uzivatele
		// Zpracování volby přes switch();
		switch (volba)
		{
		case '1':
			// volba pro zadani bodu studenta
			zadavaniBodu(seznamPredmetu, pocetPredmetu, seznamStudentu, pocetStudentu); 
			break;
		case '2':
			// volba pro vypis databaze
			vypisDatabaze(seznamPredmetu, pocetPredmetu, seznamStudentu, pocetStudentu);
			break;
		case '3':
			// volba pro přidání studenta
			pridatStudenta(seznamPredmetu, pocetPredmetu, seznamStudentu, pocetStudentu);
			break;
		case '4':
			// volba pro smazání studenta
			smazatStudenta(seznamPredmetu, pocetPredmetu, seznamStudentu, pocetStudentu);
			break;
		case 's': // dokaže vzít malé písmeno 's' i velké písmeno 'S'
		case 'S':
			// volba pro uložení změn do databáze
			ulozDatabazi(seznamPredmetu, pocetPredmetu, seznamStudentu, pocetStudentu);
			printf("\nData uspesne ulozena do souboru!\n");
			break;

		case 'q': // dokaže vzít malé písmeno 'q' i velké písmeno 'Q'
		case 'Q':
			printf("\nOdhlasuji uzivatele...\n\n"); // vypis zprávy o odhlášení uživatele
			while (!Prihlaseni()) // dokud se uživatel nepřihlásí, opakuj přihlášení
			{
				printf("Neplatne prihlaseni, zkuste to znovu.\n");
			}
			vyberPredmetuPoPrihlaseni(seznamPredmetu, pocetPredmetu); // Nastavení vybraných předmětů podle povolených předmětů po opětovném přihlášení
			break;
		default:
			printf("\nNeplatna volba, zadejte platny prikaz!\n"); // pokud vyberem cokoliv jiného než 1,2,3,4,s,q tak vypíše tuto zprávu
			break;
		}
	}

}
