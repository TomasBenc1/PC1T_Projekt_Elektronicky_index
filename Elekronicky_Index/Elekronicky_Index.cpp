// Elekronicky_Index.cpp: Definuje vstupní bod pro aplikaci.
//

#include "Elekronicky_Index.h"

using namespace std;

bool Prihlaseni()
{
	char UserName[50];
	char Password[50];

	// Uzivatelsky vstup 
	printf("*********************************\n");
	printf("*\tElektronicky Index\t*\n");
	printf("*********************************\n");
	printf("Zadej jmeno:");
	scanf("%s", &UserName);
	printf("Zadej heslo:");
	scanf("%s", &Password);

	// Porovnani jestli je heslo a jmeno spravne
	if (strcmp(UserName, "jeff") == 0 && strcmp(Password ,"tajneheslo") == 0)
	{
		return true; 
	}
	else
	{
		return false;
	}
}


int main()
{
	// Prihlaseni
	while (true)
	{
		if (Prihlaseni() == true)
		{
			printf("Uspesne prihlaseni!!\n");
			// VyberPretmetu();
			break;
		}
		else
		{
			printf("!! Spatne heslo nebo uzivateske jmeno !!\n");

		}
	}
	
}
