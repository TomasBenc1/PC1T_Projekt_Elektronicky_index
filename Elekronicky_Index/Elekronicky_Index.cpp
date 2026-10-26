// Elekronicky_Index.cpp: Definuje vstupní bod pro aplikaci.
//

#include "Elekronicky_Index.h"
#include <String.h>
#include <fstream>
using namespace std;

// Globalni promenne
bool uzivatelPrihlasen = false;

#define MAX_PREDMETU 20
#define MAX_STUDENTU 100

//structura pro uchovani informaci o predmetu
struct Predmet
{
	char zkratka[10];
	char nazev[50];
	bool vybran;
};

struct StudentZaznam
{
	char zkratkaPredmetu[10];
	int id;
	char jmeno[50];
	float bodyCviceni;
	float bodyTesty;
	float bodyZkouska;
};



bool Prihlaseni()
{
	char UserName[50];
	char Password[50];

	bool overeno = false;
	char fileUser[50];
	char filePass[50];


	// Uzivatelsky vstup 
	printf("*********************************\n");
	printf("*\tElektronicky Index\t*\n");
	printf("*********************************\n");
	printf("Zadejte uzivatelske jmeno:");
	scanf_s("%s", &UserName, 50);
	printf("Zadejte heslo:");
	scanf_s("%s", &Password, 50);

	// nacteni souboru s predmety
	FILE* souborHesla;

	souborHesla = fopen("./Databaze/topsecret.txt", "r");
	if (souborHesla == NULL)
	{
		printf("Soubor se nepodarilo otevrit\n");
		return -1;
	}

	char radek[100];
	while (fgets(radek, sizeof(radek), souborHesla) != NULL)
	{
		radek[strcspn(radek, "\n")] = 0; // Odstraneni konce radku

		if (sscanf_s(radek, "%49[^;];%49s",
			fileUser, (unsigned)sizeof(fileUser),
			filePass, (unsigned)sizeof(filePass)) == 2)
		{
			// 4. a 5. Krok: Postupné porovnání
			bool jmenoOvereno= (strcmp(UserName, fileUser) == 0);
			bool hesloOvereno = (strcmp(Password, filePass) == 0);

			if (jmenoOvereno && hesloOvereno)
			{
				overeno = true;
				uzivatelPrihlasen = true;
				// Po úspěšném přihlášení zobrazíme menu
				printf("\n=============================\n");
				printf("   Uspesne prihlaseni!\n");
				printf("=============================\n");
				break; // Našli jsme shodu, končíme prohledávání				
			}
		}
	}
	fclose(souborHesla);
	return overeno;
}

char VypocetZnamky(int PocetBodu)
{
	if (PocetBodu <= 49)
		return 'F';
	else if (PocetBodu <= 59)
		return 'E';
	else if (PocetBodu <= 69)
		return 'D';
	else if (PocetBodu <= 79)
		return 'C';
	else if (PocetBodu <= 89)
		return 'B';
	else if (PocetBodu <= 100)
		return 'A';

}

int zobrazeniPredmetu()
{
	printf("\n---zobrazit Predmet---\n");
	// nacteni souboru s predmety
	FILE* souborPredmety;

	souborPredmety = fopen("./Databaze/Predmety.txt", "r");
	if (souborPredmety == NULL)
	{
		printf("Soubor se nepodarilo otevrit\n");
		return -1;
	}
	
	char radek[100];
	int cislo = 1;
	// Cteni souboru radek po radku
	while (fgets(radek, sizeof(radek), souborPredmety) != NULL) {
		printf("%d. %s", cislo++, radek);
	}

	fclose(souborPredmety);
	return 0;
}

bool nacteniDatabaze(Predmet seznamPredmetu[], int& pocetPredmetu,StudentZaznam seznamStudentu[], int& pocetStudentu)
{
	// nacteni souboru s predmety
	FILE* souborDatabaze;
	souborDatabaze = fopen("./Databaze/databaze.txt", "r");
	if (souborDatabaze == NULL)
	{
		printf("Soubor se nepodarilo otevrit\n");
		return false;
	}

	char radek[150];
	int sekce = 0; // 0 = nic, 1 = predmety, 2 = body

	while (fgets(radek, sizeof(radek), souborDatabaze) != NULL)
	{
		radek[strcspn(radek, "\r\n")] = '\0';

		if (radek[0] == '\0' || radek[0] == '#')
		{
			continue;
		}

		if (strcmp(radek, "[PREDMETY]") == 0)
		{
			sekce = 1;
			continue;
		}
		else if (strcmp(radek, "[BODY]") == 0)
		{
			sekce = 2;
			continue;
		}

		
		if (sekce == 1)
		{
			
			Predmet p;
			p.vybran = false;

			if (sscanf_s(radek, "%19[^;];%79[^\n]",
				p.zkratka, (unsigned)sizeof(p.zkratka),
				p.nazev, (unsigned)sizeof(p.nazev)) == 2)
			{
				seznamPredmetu[pocetPredmetu++] = p;
			}
		}
		else if (sekce == 2)
		{
			StudentZaznam s;

			if (sscanf_s(radek, "%19[^;];%d;%49[^;];%f;%f;%f",
				s.zkratkaPredmetu, (unsigned)sizeof(s.zkratkaPredmetu),
				&s.id,
				s.jmeno, (unsigned)sizeof(s.jmeno),
				&s.bodyCviceni,
				&s.bodyTesty,
				&s.bodyZkouska) == 6)
			{

				seznamStudentu[pocetStudentu++] = s;
			}
		}
	}

	fclose(souborDatabaze);
	return true;

}

//tady si s tim Ondro pohraj xdd
void volbaPredmetu()
{ 

}

void ulozDatabazi()
{

}

void pridatStudenta()
{

}

void smazatStudenta()
{

}

void zadavaniBodu()
{

}

// je jen pro kontrolu nacteni databaze, vypise vsechny predmety a vsechny studenty s jejich body a znamkou
// potom se to musi zmenit tak ze se budou vypisovat jen studenti z vybranych predmetu a jejich body a znamky
void vypisDatabaze(Predmet predmety[], int pocetPredmetu,StudentZaznam studenti[], int pocetStudentu)
{
	printf("\n================================================================================\n");
	printf("                             OBSAH NACTENE DATABAZE                             \n");
	printf("================================================================================\n");

	// 1. Výpis předmětů
	printf("\n--- NACTENE PREDMETY (%d) ---\n", pocetPredmetu);
	if (pocetPredmetu == 0)
	{
		printf("Zadne predmety nebyly nacteny.\n");
	}
	else
	{
		for (int i = 0; i < pocetPredmetu; ++i)
		{
			printf("%d. [%-10s] %-30s | Zvolen pro spravu: %s\n",
				i + 1,
				predmety[i].zkratka,
				predmety[i].nazev,
				predmety[i].vybran ? "ANO" : "NE");
		}
	}

	
	printf("\n--- NACTENI STUDENTI A HODNOCENI (%d) ---\n", pocetStudentu);
	if (pocetStudentu == 0)
	{
		printf("Zadni studenti nebyli nacteni.\n");
	}
	else
	{
		// Hlavička tabulky
		printf("%-12s | %-8s | %-20s | %-7s | %-7s | %-7s | %-7s | %-6s\n","Predmet", "ID", "Jmeno", "Cvic.", "Testy", "Zkous.", "Celkem", "Znamka");
		printf("--------------------------------------------------------------------------------\n");

		for (int i = 0; i < pocetStudentu; ++i)
		{
			
			float celkem = studenti[i].bodyCviceni + studenti[i].bodyTesty + studenti[i].bodyZkouska;
			char znamka = VypocetZnamky((int)celkem);

			printf("%-12s | %-8d | %-20s | %7.1f | %7.1f | %7.1f | %7.1f | %4c\n",
				studenti[i].zkratkaPredmetu,
				studenti[i].id, 
				studenti[i].jmeno,
				studenti[i].bodyCviceni,
				studenti[i].bodyTesty,
				studenti[i].bodyZkouska,
				celkem,
				znamka);
		}
	}
	printf("================================================================================\n\n");
}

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
	// vybrani predmetu pro upravu
	//VolbaPredmetu();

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
		printf("5. Zmenit zvolene predmety \n");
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
			// zadavaniBodu();
			printf("\n[TODO: zadavaniBodu]\n");
			break;

		case '2':
			printf("\n[vypsani celedatabaze]\n");
			vypisDatabaze(seznamPredmetu, pocetPredmetu, seznamStudentu, pocetStudentu);
			break;
		case '3':
			// prdaniStudenta();
			printf("\n[TODO pridat studenta]\n");
			break;

		case '4':
			// smazaniStudenta();
			printf("\n[TODO: Smazání studenta]\n");
			break;

		case '5':
			//VolbaPredmetu();
			break;

		case 's':
		case 'S':
			// UlozDatabazi();
			printf("\nData uspesne ulozena do souboru!\n");
			break;

		case 'q':
		case 'Q':
			printf("\nOdhlasuji uzivatele...\n\n");
			while (!Prihlaseni()) // opětovné přihlášení po odhlášení
			{
				printf("Neplatne prihlaseni, zkuste to znovu.\n");
			}
			break;
		default:
			printf("\nNeplatna volba, zadejte platny prikaz!\n");
			break;
		}
	}

}
