// Elekronicky_Index.cpp: Definuje vstupní bod pro aplikaci.
//

#include "Elekronicky_Index.h"
#include <String.h>
#include <fstream>
#include "Funkce.h"

using namespace std;



int main()
{
	while (!Prihlaseni())
	{
		printf("Neplatne prihlaseni, zkuste to znovu.\n");
	}
	Predmet seznamPredmetu[MAX_PREDMETU];
	int pocetPredmetu = 0;

	StudentZaznam seznamStudentu[MAX_STUDENTU];
	int pocetStudentu = 0;
	// nacteni databaze
	nacteniDatabaze(seznamPredmetu, pocetPredmetu, seznamStudentu, pocetStudentu);
	// Nastaveni vybraných předmětů podle povolených předmětů
	vyberPredmetuPoPrihlaseni(seznamPredmetu,pocetPredmetu);

	while (uzivatelPrihlasen)
	{

		//vypis databaze kontrola
		//vypisDatabaze(seznamPredmetu, pocetPredmetu, seznamStudentu, pocetStudentu);

		// UI 
		printf("\n---------------- HLAVNI MENU ----------------\n");
		printf("1. Zadat / upravit body studenta \n");
		printf("2. Prehled znamek ve vybranych predmetech \n");
		printf("3. Pridat studenta do predmetu \n");
		printf("4. Smazat studenta z predmetu\n");
		printf("s. Ulozit zmeny do databaze (Ukol 5)\n");
		printf("q. Odhlasit se\n");
		printf("---------------------------------------------\n");
		printf("Vase volba: ");

		char volba;
		scanf_s(" %c", &volba, 1); // ziskání volby od uzivatele
		// Zpracování volby
		switch (volba)
		{
		case '1':
			zadavaniBodu(seznamPredmetu, pocetPredmetu, seznamStudentu, pocetStudentu);
			break;
		case '2':
			vypisDatabaze(seznamPredmetu, pocetPredmetu, seznamStudentu, pocetStudentu);
			break;
		case '3':
			pridatStudenta(seznamPredmetu, pocetPredmetu, seznamStudentu, pocetStudentu);
			break;
		case '4':
			smazatStudenta(seznamPredmetu, pocetPredmetu, seznamStudentu, pocetStudentu);
			break;
		case 's':
		case 'S':
			ulozDatabazi(seznamPredmetu, pocetPredmetu, seznamStudentu, pocetStudentu);
			printf("\nData uspesne ulozena do souboru!\n");
			break;

		case 'q':
		case 'Q':
			printf("\nOdhlasuji uzivatele...\n\n");
			while (!Prihlaseni()) // opětovné přihlášení po odhlášení
			{
				printf("Neplatne prihlaseni, zkuste to znovu.\n");
			}
			vyberPredmetuPoPrihlaseni(seznamPredmetu, pocetPredmetu); // Nastavení vybraných předmětů podle povolených předmětů po opětovném přihlášení
			break;
		default:
			printf("\nNeplatna volba, zadejte platny prikaz!\n");
			break;
		}
	}

}
