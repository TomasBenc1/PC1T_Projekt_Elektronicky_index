// Elekronicky_Index.cpp: Definuje vstupní bod pro aplikaci.
//

#include "Elekronicky_Index.h"
#include <String.h>
#include <fstream>
using namespace std;


bool Prihlaseni()
{
	char UserName[50];
	char Password[50];

	
	// Uzivatelsky vstup 
	printf("*********************************\n");
	printf("*\tElektronicky Index\t*\n");
	printf("*********************************\n");
	printf("Zadejte uzivatelske jmeno:");
	scanf_s("%s", &UserName, 50);
	printf("Zadejte heslo:");
	scanf_s("%s", &Password ,50);

	// Porovnani jestli je heslo a jmeno spravne
	if (strcmp(UserName, "jeff") == 0 && strcmp(Password ,"tajneheslo") == 0) // TODO : nacitani z  userPasswords.txt
	{
		return true; 
	}
	else
	{
		return false;
	}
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

int VyberPredmetu()
{
	printf("\n---Vyber Predmetu---\n");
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

int main()
{
	
	// Prihlaseni
	while (true)
	{
		if (Prihlaseni() == true)
		{
			printf("Uspesne prihlaseni!!\n");
			VyberPredmetu();
			break;
		}
		else
		{
			printf("!! Spatne heslo nebo uzivateske jmeno !!\n");

		}
	}
	
}
