#include "stdio.h"
#include <String.h>
#include <fstream>
#include "Funkce.h"

// Globalni promenne
bool uzivatelPrihlasen = false;
char povolenePredmety[MAX_PREDMETU][10];
int pocetPovolenychPredmetu = 0;
char aktualniUzivatel[50] = "";


#define MAX_PREDMETU 20
#define MAX_STUDENTU 100

bool maUzivatelPovoleni(const char* zkratka)
{
	for (int i = 0; i < pocetPovolenychPredmetu; ++i)
	{
		if (strcmp(povolenePredmety[i], zkratka) == 0)
		{
			return true;
		}
	}

	return false;
}

bool Prihlaseni()
{
	char UserName[50];
	char Password[50];

	bool overeno = false;
	char fileUser[50];
	char filePass[50];
	char pravaUprav[150];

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

	souborHesla = fopen("../../../Databaze_testovani/topsecret.txt", "r");
	if (souborHesla == NULL)
	{
		printf("Soubor se nepodarilo otevrit\n");
		return false;
	}

	char radek[200];
	while (fgets(radek, sizeof(radek), souborHesla) != NULL)
	{
		radek[strcspn(radek, "\n")] = 0; // Odstraneni konce radku

		if (sscanf_s(radek, "%49[^;];%49[^;];%149[^\n]",
			fileUser, (unsigned)sizeof(fileUser),
			filePass, (unsigned)sizeof(filePass),
			pravaUprav, (unsigned)sizeof(pravaUprav)) == 3)
			// nacte napriklad  fileUser = " filePass =  a pravaUprav = "premet1;predmet2;premet3"

		{
			// 4. a 5. Krok: Postupné porovnání
			bool jmenoOvereno = (strcmp(UserName, fileUser) == 0);
			bool hesloOvereno = (strcmp(Password, filePass) == 0);

			if (jmenoOvereno && hesloOvereno)
			{
				pocetPovolenychPredmetu = 0;

				char* kontext = nullptr;
				char* zkratka = strtok_s(pravaUprav, ";", &kontext);

				while (zkratka != nullptr &&
					pocetPovolenychPredmetu < MAX_PREDMETU)
				{
					strcpy_s(
						povolenePredmety[pocetPovolenychPredmetu],
						sizeof(povolenePredmety[pocetPovolenychPredmetu]),
						zkratka);

					pocetPovolenychPredmetu++;
					zkratka = strtok_s(nullptr, ";", &kontext);
				}
				
				strcpy_s(aktualniUzivatel, sizeof(aktualniUzivatel), UserName);

				overeno = true;
				uzivatelPrihlasen = true;
				
				// UI
				printf("\n=============================\n");
				printf("   Uspesne prihlaseni!\n");
				printf("=============================\n");
			
				break; // ukonceni cyklu, pokud je uzivatel overen				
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
	else if (PocetBodu > 100)
		return 'A'; 
	else return 'X'; // Chyba, neplatny pocet bodu

}

int zobrazeniPredmetu()
{
	printf("\n---zobrazit Predmet---\n");
	// nacteni souboru s predmety
	FILE* souborPredmety;

	souborPredmety = fopen("../../../Databaze_testovani/databaze.txt", "r");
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

bool jePredmetVybran(Predmet predmety[], int pocetPredmetu, const char* zkratka)
{
	// Kontrola, zda předmět existuje a je vybraný
	for (int i = 0; i < pocetPredmetu; ++i)
	{
			if (strcmp(predmety[i].zkratka, zkratka) == 0)
			{
				return predmety[i].vybran;
			}
		// Pokud se předmět nenašel, funkce vrátí false níže
	}
	return false;
}

bool nacteniDatabaze(Predmet seznamPredmetu[], int& pocetPredmetu, StudentZaznam seznamStudentu[], int& pocetStudentu)
{
	// nacteni souboru s predmety
	FILE* souborDatabaze;
	souborDatabaze = fopen("../../../Databaze_testovani/databaze.txt", "r");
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

			if (sscanf_s(radek, "%9[^;];%49[^\n]",
				p.zkratka, (unsigned)sizeof(p.zkratka),
				p.nazev, (unsigned)sizeof(p.nazev)) == 2)
			{
				seznamPredmetu[pocetPredmetu++] = p;
			}
		}
		else if (sekce == 2)
		{
			StudentZaznam s;

			if (sscanf_s(radek, "%9[^;];%d;%49[^;];%f;%f;%f",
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

void volbaPredmetu(Predmet predmety[], int pocetPredmetu)
{
	int volba = -1;

	while (volba != 0)
	{
		int zobrazeneIndexy[MAX_PREDMETU];
		int pocetZobrazenych = 0;

		printf("\n--- VYBER PREDMETU PRO SPRAVU ---\n");

		for (int i = 0; i < pocetPredmetu; ++i)
		{
			
			zobrazeneIndexy[pocetZobrazenych] = i;

			printf("%d. [%s] %-30s (Zvolen: %s)\n",
				pocetZobrazenych + 1,
				predmety[i].zkratka,
				predmety[i].nazev,
				predmety[i].vybran ? "ANO" : "NE");

			pocetZobrazenych++;
		}

		printf("0. Potvrdit vyber a pokracovat\n");
		printf("Vase volba: ");

		if (scanf_s("%d", &volba) != 1)
		{
			while (getchar() != '\n')
			{
			}

			volba = -1;
			continue;
		}

		if (volba > 0 && volba <= pocetZobrazenych)
		{
			int indexPredmetu = zobrazeneIndexy[volba - 1];
			predmety[indexPredmetu].vybran =
				!predmety[indexPredmetu].vybran;
		}
		else if (volba != 0)
		{
			printf("Neplatna volba.\n");
		}
	}
}

void ulozDatabazi(Predmet predmety[], int pocetPredmetu, StudentZaznam studenti[], int pocetStudentu)
{
	FILE* souborDatabaze = fopen("../../../Databaze_testovani/databaze.txt", "w");
	if (souborDatabaze == NULL)
	{
		printf("\nChyba: Soubor databaze se nepodarilo otevrit pro zapis!\n");
		return;
	}

	fprintf(souborDatabaze, "[PREDMETY]\n");
	for (int i = 0; i < pocetPredmetu; ++i)
	{
		fprintf(souborDatabaze, "%s;%s\n", predmety[i].zkratka, predmety[i].nazev);
	}

	fprintf(souborDatabaze, "\n[BODY]\n");
	for (int i = 0; i < pocetStudentu; ++i)
	{
		fprintf(souborDatabaze, "%s;%d;%s;%.1f;%.1f;%.1f\n",
			studenti[i].zkratkaPredmetu,
			studenti[i].id,
			studenti[i].jmeno,
			studenti[i].bodyCviceni,
			studenti[i].bodyTesty,
			studenti[i].bodyZkouska);
	}

	fclose(souborDatabaze);
	printf("\nData byla uspesne ulozena do souboru!\n");

}

void pridatStudenta(Predmet predmety[], int pocetPredmetu, StudentZaznam studenti[], int& pocetStudentu)
{
	if (pocetStudentu >= MAX_STUDENTU)
	{
		printf("\nChyba: Kapacita databaze studentu je plna!\n");
		return;
	}

	printf("\n--- PRIDAT STUDENTA DO PREDMETU ---\n");
	printf("Dostupne zvolene predmety:\n");
	bool asponJeden = false;
	for (int i = 0; i < pocetPredmetu; ++i)
	{
		if (predmety[i].vybran)
		{
			printf("- %s (%s)\n", predmety[i].zkratka, predmety[i].nazev);
			asponJeden = true;
		}
	}

	if (!asponJeden)
	{
		printf("Nemate zvoleny zadny predmet! Nejprve si zvolte predmety (volba 5).\n");
		return;
	}

	StudentZaznam novy;
	printf("Zadejte zkratku predmetu: ");
	scanf_s("%9s", novy.zkratkaPredmetu, (unsigned)sizeof(novy.zkratkaPredmetu));

	
	if (!jePredmetVybran(predmety, pocetPredmetu, novy.zkratkaPredmetu))
	{
		printf("Chyba: Tento predmet neexistuje nebo ho nemate zvoleny pro spravu!\n");
		return;
	}
	

	printf("Zadejte ID studenta (cislo): ");
	scanf_s("%d", &novy.id);

	for (int i = 0; i < pocetStudentu; ++i)  //kontrola
	{
		if (studenti[i].id == novy.id && strcmp(studenti[i].zkratkaPredmetu, novy.zkratkaPredmetu) == 0)
		{
			printf("Chyba: Student s timto ID je jiz v tomto predmetu zapsan!\n");
			return;
		}
	}

	printf("Zadejte jmeno a prijmeni studenta: ");
	scanf_s(" %49[^\n]", novy.jmeno, (unsigned)sizeof(novy.jmeno)); //49 protože konečný pole

	novy.bodyCviceni = 0.0f;
	novy.bodyTesty = 0.0f;
	novy.bodyZkouska = 0.0f;

	studenti[pocetStudentu++] = novy;
	printf("Student %s (ID: %d) byl uspesne pridan do predmetu %s.\n", novy.jmeno, novy.id, novy.zkratkaPredmetu);
}

void smazatStudenta(Predmet predmety[], int pocetPredmetu, StudentZaznam studenti[], int& pocetStudentu)
{
	char zkratka[10];
	int id;

	printf("\n--- SMAZAT STUDENTA Z PREDMETU ---\n");
	printf("Zadejte zkratku predmetu: ");
	scanf_s("%9s", zkratka, (unsigned)sizeof(zkratka));

	
	if (!jePredmetVybran(predmety, pocetPredmetu, zkratka))
	{
		printf("Chyba: Tento predmet nemate zvoleny pro spravu!\n");
		return;
	}
	

	printf("Zadejte ID studenta ke smazani: ");
	scanf_s("%d", &id);

	for (int i = 0; i < pocetStudentu; ++i)
	{
		if (studenti[i].id == id && strcmp(studenti[i].zkratkaPredmetu, zkratka) == 0)
		{
			// Posunuti ostatnich zaznamu v poli doleva
			for (int j = i; j < pocetStudentu - 1; ++j)
			{
				studenti[j] = studenti[j + 1];
			}
			pocetStudentu--;
			printf("Student s ID %d byl uspesne odebran z predmetu %s.\n", id, zkratka);
			return;
		}
	}

	printf("Chyba: Student s ID %d nebyl v predmetu %s nalezen.\n", id, zkratka);
}

void zadavaniBodu(Predmet predmety[], int pocetPredmetu, StudentZaznam studenti[], int pocetStudentu)
{
	char zkratka[10];
	int id;

	printf("\n--- ZADAT / UPRAVIT BODY STUDENTA ---\n");
	printf("Zadejte zkratku predmetu: ");
	scanf_s("%9s", zkratka, (unsigned)sizeof(zkratka));

	
	if (!jePredmetVybran(predmety, pocetPredmetu, zkratka))
	{
		printf("Chyba: Tento predmet nemate zvoleny pro spravu!\n");
		return;
	}
	
	printf("Zadejte ID studenta: ");
	scanf_s("%d", &id);

	for (int i = 0; i < pocetStudentu; ++i)
	{
		if (studenti[i].id == id && strcmp(studenti[i].zkratkaPredmetu, zkratka) == 0)
		{
			printf("\nStudent: %s (Predmet: %s)\n", studenti[i].jmeno, studenti[i].zkratkaPredmetu);
			printf("Aktualni body -> Cviceni: %.1f | Testy: %.1f | Zkouska: %.1f\n",
				studenti[i].bodyCviceni, studenti[i].bodyTesty, studenti[i].bodyZkouska);

			printf("Zadejte nove body za cviceni: ");
			scanf_s("%f", &studenti[i].bodyCviceni);
			printf("Zadejte nove body za testy: ");
			scanf_s("%f", &studenti[i].bodyTesty);
			printf("Zadejte nove body za zkousku: ");
			scanf_s("%f", &studenti[i].bodyZkouska);

			float celkem = studenti[i].bodyCviceni + studenti[i].bodyTesty + studenti[i].bodyZkouska;
			printf("Body byly aktualizovany. Celkem: %.1f b., Znamka: %c\n", celkem, VypocetZnamky((int)celkem));
			return;
		}
	}
	printf("Chyba: Student s ID %d nebyl v predmetu %s nalezen.\n", id, zkratka);
}

// je jen pro kontrolu nacteni databaze, vypise vsechny predmety a vsechny studenty s jejich body a znamkou
void vypisDatabaze(Predmet predmety[], int pocetPredmetu, StudentZaznam studenti[], int pocetStudentu)
{
	printf("\n================================================================================\n");
	printf("                             OBSAH												\n");
	printf("================================================================================\n");

	
	// nacteni predmetu
	printf("\n--- NACTENE PREDMETY (%d) ---\n", pocetPredmetu);
	if (pocetPredmetu == 0)
	{
		printf("Zadne predmety nebyly nacteny.\n");
	}
	else
	{
		for (int i = 0; i < pocetPredmetu; ++i)
		{
			printf("%d. [%-10s] %-30s | Zvolen pro spravu: %s\n",i + 1, predmety[i].zkratka, predmety[i].nazev, predmety[i].vybran ? "ANO" : "NE");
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
		printf("%-12s | %-8s | %-20s | %-7s | %-7s | %-7s | %-7s | %-6s\n", "Predmet", "ID", "Jmeno", "Cvic.", "Testy", "Zkous.", "Celkem", "Znamka"); // - zarovna text doleva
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

void vyberPredmetuPoPrihlaseni(Predmet seznamPredmetu[], int pocetPredmetu)
{
	for (int i = 0; i < pocetPredmetu; ++i)
	{
		seznamPredmetu[i].vybran =
			maUzivatelPovoleni(seznamPredmetu[i].zkratka);
	}

	printf("\nVase ulozene predmety:\n");

	for (int i = 0; i < pocetPredmetu; ++i)
	{
		printf("%d. [%s] %-30s (Zvolen: %s)\n",
			i + 1,
			seznamPredmetu[i].zkratka,
			seznamPredmetu[i].nazev,
			seznamPredmetu[i].vybran ? "ANO" : "NE");
	}

	char zmenitPredmety;
	printf("\nChcete vyber predmetu zmenit? (a/n): ");
	scanf_s(" %c", &zmenitPredmety, 1);

	if (zmenitPredmety == 'a' || zmenitPredmety == 'A')
	{
		// vybrani predmetu pro spravu
		volbaPredmetu(seznamPredmetu, pocetPredmetu);

		//ulozeni zmen do databaze (nove povoleni)
		ulozVybranePredmety(seznamPredmetu, pocetPredmetu);
	}
}

void ulozVybranePredmety(const Predmet predmety[], int pocetPredmetu)
{
	const char* cesta =
		"../../../Databaze_testovani/topsecret.txt";

	FILE* vstup = fopen(cesta, "r");
	FILE* vystup = fopen(
		"../../../Databaze_testovani/topsecret_tmp.txt",
		"w");

	if (vstup == nullptr || vystup == nullptr)
	{
		printf("Vyber predmetu se nepodarilo ulozit.\n");

		if (vstup != nullptr)
		{
			fclose(vstup);
		}

		if (vystup != nullptr)
		{
			fclose(vystup);
		}

		return;
	}

	char radek[200];
	char uzivatel[50];
	char heslo[50];
	char starePredmety[150];

	while (fgets(radek, sizeof(radek), vstup) != nullptr)
	{
		int pocet = sscanf_s(
			radek,
			"%49[^;];%49[^;];%149[^\n]",
			uzivatel,
			(unsigned)sizeof(uzivatel),
			heslo,
			(unsigned)sizeof(heslo),
			starePredmety,
			(unsigned)sizeof(starePredmety));

		if (pocet >= 2 &&
			strcmp(uzivatel, aktualniUzivatel) == 0)
		{
			fprintf(vystup, "%s;%s", uzivatel, heslo);

			for (int i = 0; i < pocetPredmetu; ++i)
			{
				if (predmety[i].vybran)
				{
					fprintf(vystup, ";%s",
						predmety[i].zkratka);
				}
			}

			fprintf(vystup, "\n");
		}
		else
		{
			fputs(radek, vystup);
		}
	}

	fclose(vstup);
	fclose(vystup);

	remove(cesta);

	rename(
		"../../../Databaze_testovani/topsecret_tmp.txt",
		cesta);

	printf("Vybrane predmety byly ulozeny.\n");
}