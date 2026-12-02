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

// Funkce pro kontrolu, zda má uživatel povolení pro daný předmět
bool maUzivatelPovoleni(const char* zkratka) // const char* zkratka je ukazatel na retězec se zkatkou předmětu, const zajistí že se zkratka nezmění
{
	for (int i = 0; i < pocetPovolenychPredmetu; ++i) //procházi podle globalni promenne povolenePredmety a porovnava zkratku s kazdym prvkem
	{
		if (strcmp(povolenePredmety[i], zkratka) == 0) // zde je vyuzita funkce strcmp, která porovnává dva řetězce a vrací 0, pokud jsou stejné
		{
			return true; // a pokud je nalezena shoda, funkce vrací true, což znamená, že uživatel má povolení pro daný předmět
		}
	}
	return false; // jinak funkce vrací false, což znamená, že uživatel nemá povolen žádný předmět
}

// funkce která hlídá přihlášení uživatele a porovná je s databázi topsecret.txt kde je to uložené jako plaintext
bool Prihlaseni()
{
	// Promene pro uchovaní zadaných udajů z konzole
	char UserName[50];
	char Password[50];
	// proměnná pro uchování informace o tom, zda bylo přihlášení úspěšné
	bool overeno = false;
	// Promene pro uchovaní udajů z databaze
	char fileUser[50];
	char filePass[50];
	char pravaUprav[150];

	// Uzivatelsky vstup 
	printf("*********************************\n");
	printf("*\tElektronicky Index\t*\n");
	printf("*********************************\n");
	printf("Zadejte uzivatelske jmeno:");
	scanf_s("%s", &UserName, 50);
	printf("Zadejte heslo:"); // TODO: Zabezpečit heslo, aby nebylo vidět při zadávání
	scanf_s("%s", &Password, 50);

	// nacteni databeze z topsecret.txt a porovnání s uživatelským vstupem
	FILE* souborHesla; // soubor pro uchování dat z topsecret.txt

	souborHesla = fopen("../../../Databaze_testovani/topsecret.txt", "r"); // otevereni topsecret.txt pro čtení.
	if (souborHesla == NULL) // kontrola, jestli jde soubor otevřít.
	{
		printf("Soubor se nepodarilo otevrit\n");
		return -1;
	}

	char radek[200]; // proměnná pro uchování jednoho řádku z topsecret.txt, je alokovaná na 200 znaků, což by "mělo" stačit
	while (fgets(radek, sizeof(radek), souborHesla) != NULL)  // tento cyklus čte řádek po řádku z topsecret.txt, dokud nedojde na konec souboru (199 + \n)
	{
		radek[strcspn(radek, "\n")] = 0; // funkce strcspn() nahradí \n za \0, aby se odstranil nový řádek na konci řádku

		/*
		logika je taková, že každý řádek v souboru topsecret.txt má formát:
		UserName;Password;predmet1;predmet2;predmet3;...;predmentN
		
		%49[^;] - cte libovolne znaky dokud nenarazi na středník, maximálně 49 znaků (možná moc na jmeno)
		;%49[^;] - cte libovolne znaky dokud nenarazi na středník, maximálně 49 znaků
		%149[^\n] - cte libovolne znaky dokud nenarazi na nový řádek, maximálně 149 znaků mělo se do toho vejít 10 předmětů po 10 znacích, ale je to jen pro jistotu, že se to vejde
		*/

		if (sscanf_s(radek, "%49[^;];%49[^;];%149[^\n]",
			fileUser, (unsigned)sizeof(fileUser),
			filePass, (unsigned)sizeof(filePass),
			pravaUprav, (unsigned)sizeof(pravaUprav)) == 3) // pokud se podaří načíst všechny tři části (uživatelské jméno, heslo a práva), pokračuje se dál
			// nacte napriklad  fileUser = " filePass =  a pravaUprav = "premet1;predmet2;premet3"

		{
			// porovnaní zadaného uživatelského jména a hesla s těmi, které jsou načteny z databáze
			bool jmenoOvereno = (strcmp(UserName, fileUser) == 0); // podkud jsou stejné, strcmp vrací 0, takže jmenoOvereno bude true
			bool hesloOvereno = (strcmp(Password, filePass) == 0); // podkud jsou stejné, strcmp vrací 0, takže hesloOvereno bude true

			// pokud jsou obě hodnoty true, znamená to, že uživatel zadal správné jméno a heslo
			if (jmenoOvereno && hesloOvereno)
			{
				// reset pokud se nekdo odhlasi a znovu prihlasi
				pocetPovolenychPredmetu = 0; // resetuje počet povolených předmětů na 0, aby se mohly načíst nové hodnoty z databáze

				/*
				po prihláseni je nutné rozdělit práva na jednotlivé předměty
				-První rozseknutí řetězce: Funkce strtok_s hledá v pravaUprav první středník ;
				-V paměti přepíše ten středník ukončovací nulou \0
				*/

				char* kontext = nullptr; // pomocna proměnná pro strtok_s(), která uchovává kontext mezi voláními funkce, aby bylo možné pokračovat v rozdělování řetězce
				char* zkratka = strtok_s(pravaUprav, ";", &kontext); // strtok_s() rozděluje řetězec podle středníku. takže to rozdelí toto: predmet1;predmet2;predmet3;...;predmentN

				while (zkratka != nullptr && pocetPovolenychPredmetu < MAX_PREDMETU) // podmíka zajistí, že se cyklus provede, dokud jsou k dispozici další zkratky a počet povolených předmětů nepřesáhne MAX_PREDMETU
				{
					// tady se zkopíruje zkratka do 2D pole povolenePredmety, na index pocetPovolenychPredmetu, a zároveň se zvětší počet povolených předmětů o 1
					strcpy_s(
						povolenePredmety[pocetPovolenychPredmetu],
						sizeof(povolenePredmety[pocetPovolenychPredmetu]),
						zkratka);

					pocetPovolenychPredmetu++;
					zkratka = strtok_s(nullptr, ";", &kontext); // tady zacne strtok_s() hledat ale nezačne na začátku ale na posledním místě kde skončila, takže se postupně projdou všechny zkratky a uloží se do povolenePredmety
				}
				
				strcpy_s(aktualniUzivatel, sizeof(aktualniUzivatel), UserName);// uloží se aktuální uživatel do globalní proměnné aktualniUzivatel, aby bylo možné ji použít jinde v programu například ulozitvabranepredmety();

				overeno = true; // nastaví se overeno na true, aby se vědělo, že uživatel byl úspěšně přihlášen
				uzivatelPrihlasen = true; // nastaví se uzivatelPrihlasen na true, aby se vědělo, že uživatel je přihlášen a může pokračovat v programu
				
				// UI pro úspěšné přihlášení
				printf("\n=============================\n");
				printf("   Uspesne prihlaseni!\n");
				printf("=============================\n");
			
				break; // ukonceni cyklu, pokud je uzivatel overen				
			}
		}
	}
	fclose(souborHesla); // zavření souboru topsecret.txt po dokončení čtení
	return overeno; //vrací hodnotu boolean overení, která indikuje, zda bylo přihlášení úspěšné nebo ne
}

// funkce pro vypocet známky na základě počtu bodů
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

// TATO FUNKCE JE NAVÍC A NENÍ NIKDE VOLÁNA.
/*
int zobrazeniPredmetu()
{
	printf("\n---zobrazit Predmet---\n"); // UI pro zobrazení předmětů, které jsou k dispozici v databázi
	// nacteni souboru s predmety
	FILE* souborPredmety; 

	souborPredmety = fopen("../../../Databaze_testovani/databaze.txt", "r"); // otevereni souboru pro cteni
	if (souborPredmety == NULL)
	{
		printf("Soubor se nepodarilo otevrit\n");
		return -1; // muze byt i false, ale -1 je vhodnější pro indikaci chyby
	}

	char radek[2000]; // promenna do ktere se uchová vždy přečtený řádek ze souboru
	int cislo = 1; //  promenna, která slouží jako čítač pro číslování předmětů při jejich výpisu
	// Cteni souboru radek po radku
	while (fgets(radek, sizeof(radek), souborPredmety) != NULL) // cte za souboru radek po radku, dokud nedojde na konec souboru maximum je 99 radku + \n = 100
	{
		printf("%d. %s", cislo++, radek); // vypíše číslo předmětu a samotný řádek z databáze, který obsahuje zkratku a název předmětu
	}

	fclose(souborPredmety);
	return 0;
}
*/

// Funkce pro kontrolu, zda je předmět vybraný pro správu a tím pádem je může upravovat
// na vstup funkce se předává pole předmětů, počet předmětů a zkratka předmětu, který chceme zkontrolovat
/*
	Predmet predmety[] – pole všech předmětů načtených v paměti.
	int pocetPredmetu – skutečný počet platných předmětů v tomto poli (aby cyklus nečetl prázdná místa až do MAX_PREDMETU
	const char* zkratka – zkratka předmětu, který chceme zkontrolovat, zda je vybraný pro správu. const char* je použito, aby se zajistilo, že zkratka nebude změněna uvnitř funkce.
*/
bool jePredmetVybran(Predmet predmety[], int pocetPredmetu, const char* zkratka) // Funkce pro kontrolu, zda je předmět vybraný pro správu a tím pádem je může upravovat.
{
	// Kontrola, zda předmět existuje a je vybraný
	for (int i = 0; i < pocetPredmetu; ++i) // smyčka projede všechny predmety 
	{
		// Porovnání zkratky předmětu s předanou zkratkou
		if (strcmp(predmety[i].zkratka, zkratka) == 0) 
		{
			return predmety[i].vybran; // pokud se zkratka shoduje, vrátí se hodnota vybraného předmětu (true nebo false)
		}
		// Pokud se předmět nenašel, funkce vrátí false níže
	}
	return false;
}

/*
	Databaze je dělana na dve casty [body] a [predmety] a je to oddeleno sekcemi, aby se dalo jednodušeji pracovat s daty. pak mi doslo ze by to mohlo byt resene uplne cele pres ; ale tohle už jsem tam nechal
	používám tam int sekce která určuje, v jaké části souboru se nacházíme. 0 = nic, 1 = předměty, 2 = body
	1. nactu soubor a projdu ho radek po radku
	2. pokud je radek prazdny nebo zacina #, preskocim ho
	3. pokud je radek [PREDMETY], nastavim sekci na 1 a pokracuju dal
	4. pokud je radek [BODY], nastavim sekci na 2 a pokracuju dal
*/

bool nacteniDatabaze(Predmet seznamPredmetu[], int& pocetPredmetu, StudentZaznam seznamStudentu[], int& pocetStudentu) // nacteni databaze z textoveho souboru do pameti, aby se s ni dalo pracovat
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

	while (fgets(radek, sizeof(radek), souborDatabaze) != NULL) // cteni souboru radek po radku, dokud nedojde na konec souboru
	{
		radek[strcspn(radek, "\r\n")] = '\0'; // odstranění nového řádku, aby se předešlo problémům při porovnávání řetězcůs

		if (radek[0] == '\0' || radek[0] == '#') //# je komentář, takže se přeskočí a přskocí se i prázdný řádek
		{
			continue;
		}

		// prirazení sekce podle toho, v jaké části souboru se nacházíme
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
			Predmet p; //structura pro uchování informací o předmětu
			p.vybran = false;

			if (sscanf_s(radek, "%9[^;];%49[^\n]",
				p.zkratka, (unsigned)sizeof(p.zkratka),
				p.nazev, (unsigned)sizeof(p.nazev)) == 2) // == 2 znamená, že se podařilo přečíst oba očekávané hodnoty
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
	return true; // pokud se databáze načetla úspěšně, vrátí true
}

void volbaPredmetu(Predmet predmety[], int pocetPredmetu)
{
	// řízení smyčky pro výběr předmětů, dokud uživatel nezvolí možnost potvrzení výběru (0)
	int volba = -1;
	while (volba != 0)
	{
		int zobrazeneIndexy[MAX_PREDMETU];
		int pocetZobrazenych = 0;

		// UI
		printf("\n--- VYBER PREDMETU PRO SPRAVU ---\n");
		// Zobrazení seznamu předmětů s možností výběru
		/*
		pocetpredmetu je počet předmětů v databázi, takže se projde celé pole predmety a vypíše se zkratka, název a zda je vybraný nebo ne
		*/
		for (int i = 0; i < pocetPredmetu; ++i)
		{
			
			zobrazeneIndexy[pocetZobrazenych] = i;

			printf("%d. [%s] %-30s (Zvolen: %s)\n",
				pocetZobrazenych + 1,
				predmety[i].zkratka,
				predmety[i].nazev,
				predmety[i].vybran ? "ANO" : "NE"); // if statement pro zobrazení, zda je předmět vybraný nebo ne

			pocetZobrazenych++; // zvětšení počtu zobrazených předmětů, aby se správně číslovaly při výpisu
		}
		//UI pro potvrzení výběru
		printf("0. Potvrdit vyber a pokracovat\n");
		printf("Vase volba: ");

		if (scanf_s("%d", &volba) != 1) // detail kontroly vstupu, pokud uživatel zadá něco jiného než číslo, tak se to zachytí a vypíše se chybová hláška
		{
			// ochranna proti zacykleni programu
			while (getchar() != '\n') // vyprázdnění vstupního bufferu, aby se odstranily všechny neplatné znaky, které uživatel zadal
			{
			}

			volba = -1;
			continue;
		}

		if (volba > 0 && volba <= pocetZobrazenych) // pokud je volba v rozsahu zobrazených předmětů, tak se provede přepnutí vybraného předmětu
		{
			int indexPredmetu = zobrazeneIndexy[volba - 1]; // uloží se index předmětu, který uživatel zvolil, do proměnné indexPredmetu
			predmety[indexPredmetu].vybran = !predmety[indexPredmetu].vybran; // přepne hodnotu vybraného předmětu na opačnou (true -> false, false -> true)
		}
		else if (volba != 0) // pokud uživatel zadá číslo mimo rozsah zobrazených předmětů, tak se vypíše chybová hláška
		{
			printf("Neplatna volba.\n");
		}
	}
}

// Funkce pro uložení databáze do souboru
void ulozDatabazi(Predmet predmety[], int pocetPredmetu, StudentZaznam studenti[], int pocetStudentu)
{
	FILE* souborDatabaze = fopen("../../../Databaze_testovani/databaze.txt", "w"); // otevereni souboru pro zapis, pokud soubor neexistuje, tak se vytvoří nový
	if (souborDatabaze == NULL)
	{
		printf("\nChyba: Soubor databaze se nepodarilo otevrit pro zapis!\n");
		return;
	}

	fprintf(souborDatabaze, "[PREDMETY]\n"); // zapsání sekce předmětů do souboru
	// zapsání předmětů do souboru ze struktury predmety, která je polem struktur Predmet
	for (int i = 0; i < pocetPredmetu; ++i) // postupně projde všechny předměty a zapíše je do souboru, oddělené středníkem
	{
		fprintf(souborDatabaze, "%s;%s\n", predmety[i].zkratka, predmety[i].nazev); // zapsání zkratky a názvu předmětu do souboru, oddělené středníkem
	}

	// to stejne akorát pro body , ale tentokrát se zapisují body studentů do souboru ze struktury studenti, která je polem struktur StudentZaznam
	fprintf(souborDatabaze, "\n[BODY]\n"); // zapsání sekce bodů do souboru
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

	fclose(souborDatabaze); // ukončení zápisu do souboru a jeho zavření
	printf("\nData byla uspesne ulozena do souboru!\n"); // pokdu vse proběhlo vypise se do konzole hláška, že se data úspěšně uložila do souboru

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

// Funkce pro smazání studenta z předmětu
void smazatStudenta(Predmet predmety[], int pocetPredmetu, StudentZaznam studenti[], int& pocetStudentu)
{
	char zkratka[10]; // proměnná pro uchování zkratky předmětu, ze kterého chceme smazat studenta
	int id;// proměnná pro uchování ID studenta, kterého chceme smazat z předmětu

	//UI pro smazání studenta z předmětu
	printf("\n--- SMAZAT STUDENTA Z PREDMETU ---\n");
	printf("Zadejte zkratku predmetu: ");
	scanf_s("%9s", zkratka, (unsigned)sizeof(zkratka)); // načtení zkratky předmětu, ze kterého chceme smazat studenta
	/*
	(unsigned)sizeof(zkratka) - zajišťuje, že scanf_s() nebude číst více znaků, než je velikost pole zkratka, což zabraňuje přetečení bufferu a potenciálním chybám v programu.
	*/

	// kontrola jestli mame pravo upravit studenty v danem predmetu, pokud ne, tak se vypíše chybová hláška a funkce se ukončí
	if (!jePredmetVybran(predmety, pocetPredmetu, zkratka))
	{
		printf("Chyba: Tento predmet nemate zvoleny pro spravu!\n");
		return;
	}
	
	// UI pro zadání ID studenta, kterého chceme smazat z předmětu
	printf("Zadejte ID studenta ke smazani: ");
	scanf_s("%d", &id);
	
	// Procházení seznamu studentů a hledání studenta s daným ID
	for (int i = 0; i < pocetStudentu; ++i)
	{
		if (studenti[i].id == id && strcmp(studenti[i].zkratkaPredmetu, zkratka) == 0) // pokud se najde student s daným ID a zkratkou předmětu, tak se provede smazání
		{
			// Posunuti ostatnich zaznamu v poli doleva
			for (int j = i; j < pocetStudentu - 1; ++j) // posune všechny záznamy v poli studentů o jednu pozici doleva, aby se odstranil záznam studenta s daným ID
			{
				studenti[j] = studenti[j + 1]; // přepíše záznam studenta na pozici j záznamem studenta na pozici j + 1
			}
			pocetStudentu--; // sniži počet studentu o 1, protože jeden student byl smazán
			printf("Student s ID %d byl uspesne odebran z predmetu %s.\n", id, zkratka); // vypíše se hláška, že student byl úspěšně odebrán z předmětu a napise jek ID a jmeno bylo smazano
			return;
		}
	}

	printf("Chyba: Student s ID %d nebyl v predmetu %s nalezen.\n", id, zkratka); // pokud se student s daným ID a zkratkou předmětu nenajde, tak se vypíše chybová hláška
}

// Funkce pro zadání nebo úpravu bodů studenta v předmětu
void zadavaniBodu(Predmet predmety[], int pocetPredmetu, StudentZaznam studenti[], int pocetStudentu)
{
	char zkratka[10]; // proměnná pro uchování zkratky předmětu, ve kterém chceme zadat nebo upravit body studenta
	int id; // proměnná pro uchování ID studenta, kterého chceme upravit


	//UI
	printf("\n--- ZADAT / UPRAVIT BODY STUDENTA ---\n");
	printf("Zadejte zkratku predmetu: ");
	scanf_s("%9s", zkratka, (unsigned)sizeof(zkratka));

	
	if (!jePredmetVybran(predmety, pocetPredmetu, zkratka)) // kontrola prava upravy predmetu 
	{
		printf("Chyba: Tento predmet nemate zvoleny pro spravu!\n");
		return;
	}
	//UI 
	printf("Zadejte ID studenta: ");
	scanf_s("%d", &id);

	for (int i = 0; i < pocetStudentu; ++i) // procházení seznamu studentů a hledání studenta s daným ID a zkratkou předmětu
	{
		if (studenti[i].id == id && strcmp(studenti[i].zkratkaPredmetu, zkratka) == 0) // pokud se najde student s daným ID a zkratkou předmětu, tak se provede zadání nebo úprava bodů
		{
			printf("\nStudent: %s (Predmet: %s)\n", studenti[i].jmeno, studenti[i].zkratkaPredmetu); // kontrola pro konzoli zda souhlasi koho chceme
			// vypsani celeho zaznamu studenta, aby bylo jasné, jaké body má aktuálně zadané a jakou má známku
			printf("Aktualni body -> Cviceni: %.1f | Testy: %.1f | Zkouska: %.1f\n",
				studenti[i].bodyCviceni, studenti[i].bodyTesty, studenti[i].bodyZkouska);

			//UI ktere uživatele navede co a jak má zadat, aby se body aktualizovaly
			printf("Zadejte nove body za cviceni: ");
			scanf_s("%f", &studenti[i].bodyCviceni);
			printf("Zadejte nove body za testy: ");
			scanf_s("%f", &studenti[i].bodyTesty);
			printf("Zadejte nove body za zkousku: ");
			scanf_s("%f", &studenti[i].bodyZkouska);

			float celkem = studenti[i].bodyCviceni + studenti[i].bodyTesty + studenti[i].bodyZkouska;
			printf("Body byly aktualizovany. Celkem: %.1f b., Znamka: %c\n", celkem, VypocetZnamky((int)celkem)); // vypsani pro kontrolu a zavolani funkce vypocet znamky
			return;
		}
	}
	printf("Chyba: Student s ID %d nebyl v predmetu %s nalezen.\n", id, zkratka); // pokud nexistuje student s daným ID a zkratkou předmětu, tak se vypíše chybová hláška
}

// je jen pro kontrolu nacteni databaze, vypise vsechny predmety a vsechny studenty s jejich body a znamkou
void vypisDatabaze(Predmet predmety[], int pocetPredmetu, StudentZaznam studenti[], int pocetStudentu)
{
	printf("\n================================================================================\n");
	printf("                             OBSAH												\n");
	printf("================================================================================\n");

	
	// nacteni predmetu
	printf("\n--- NACTENE PREDMETY (%d) ---\n", pocetPredmetu);
	// pokud není načten žádný předmět, vypíše se hláška, že žádné předměty nebyly načteny
	if (pocetPredmetu == 0)
	{
		printf("Zadne predmety nebyly nacteny.\n");
	}
	else
	{
		// vypíše se seznam všech načtených předmětů s jejich zkratkou, názvem a informací, zda je vybraný pro správu nebo ne
		for (int i = 0; i < pocetPredmetu; ++i)
		{
			printf("%d. [%-10s] %-30s | Zvolen pro spravu: %s\n",i + 1, predmety[i].zkratka, predmety[i].nazev, predmety[i].vybran ? "ANO" : "NE");
		}
	}


	printf("\n--- NACTENI STUDENTI A HODNOCENI (%d) ---\n", pocetStudentu);
	// pokud není načten žádný student, vypíše se hláška, že žádní studenti nebyli načteni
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
			// vypocet celkovych bodu a znamky pro kazdeho studenta
			float celkem = studenti[i].bodyCviceni + studenti[i].bodyTesty + studenti[i].bodyZkouska;
			char znamka = VypocetZnamky((int)celkem);

			// vypsani informaci o studentech v tabulce s pevnou šířkou sloupců, aby byla tabulka přehledná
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
		seznamPredmetu[i].vybran = maUzivatelPovoleni(seznamPredmetu[i].zkratka);
	}

	printf("\nVase ulozene predmety:\n");
	// projde seznam všech předmětů a vypíše jejich zkratku, název a informaci, zda je vybraný pro správu nebo ne
	for (int i = 0; i < pocetPredmetu; ++i)
	{
		printf("%d. [%s] %-30s (Zvolen: %s)\n",
			i + 1,
			seznamPredmetu[i].zkratka,
			seznamPredmetu[i].nazev,
			seznamPredmetu[i].vybran ? "ANO" : "NE");
	}

	char zmenitPredmety;
	// UI pro dotaz, zda chce uživatel změnit výběr předmětů pro správu
	printf("\nChcete vyber predmetu zmenit? (a/n): ");
	scanf_s(" %c", &zmenitPredmety, 1);

	// pokud uživatel zadá 'a' nebo 'A', tak se zavolá funkce volbaPredmetu() pro výběr předmětů a následně se uloží vybrané předměty do databáze
	if (zmenitPredmety == 'a' || zmenitPredmety == 'A')
	{
		// vybrani predmetu pro spravu
		volbaPredmetu(seznamPredmetu, pocetPredmetu);

		//ulozeni zmen do databaze (nove povoleni)
		ulozVybranePredmety(seznamPredmetu, pocetPredmetu);
	}
}
// Funkce pro uložení vybraných předmětů pouze do souboru topsecret.txt
void ulozVybranePredmety(const Predmet predmety[], int pocetPredmetu)
{
	const char* cesta = "../../../Databaze_testovani/topsecret.txt"; // cesta k souboru, do kterého se uloží vybrané předměty

	FILE* vstup = fopen(cesta, "r"); // otevre stary topsecret.txt pro cteni, aby se mohlo zkopírovat jeho obsah do noveho souboru
	FILE* vystup = fopen("../../../Databaze_testovani/topsecret_tmp.txt", "w"); // otevre novy topsecret_tmp.txt pro zapis, do kterého se uloží aktualizovaný obsah souboru topsecret.txt s vybranými předměty

	// kontrola, zda se soubory otevřely správně, pokud ne, vypíše se chybová hláška a funkce se ukončí
	if (vstup == nullptr || vystup == nullptr)
	{
		printf("Vyber predmetu se nepodarilo ulozit.\n");
		// zavření souborů, pokud byly otevřeny
		if (vstup != nullptr)
		{
			fclose(vstup);
		}
		// zavření souborů, pokud byly otevřeny
		if (vystup != nullptr)
		{
			fclose(vystup);
		}
		return;
	}

	
	char radek[200];// proměnná pro uchování aktuálního řádku ze souboru topsecret.txt, který se právě čte
	char uzivatel[50];// proměnná pro uchování uživatelského jména, které se načte ze souboru topsecret.txt
	char heslo[50];// proměnná pro uchování hesla, které se načte ze souboru topsecret.txt
	char starePredmety[150]; // proměnná pro uchování starých vybraných předmětů, které se načtou ze souboru topsecret.txt, ale nebudou se dále používat, protože se přepíší novými vybranými předměty

	while (fgets(radek, sizeof(radek), vstup) != nullptr) // čte soubor topsecret.txt řádek po řádku, dokud nedojde na konec souboru
	{
		// sscanf_s() se používá k načtení jednotlivých částí řádku (uživatelské jméno, heslo a staré vybrané předměty) ze souboru topsecret.txt.
		int pocet = sscanf_s(
			radek,
			"%49[^;];%49[^;];%149[^\n]",
			uzivatel,
			(unsigned)sizeof(uzivatel),
			heslo,
			(unsigned)sizeof(heslo),
			starePredmety,
			(unsigned)sizeof(starePredmety));

		// pokud se podařilo načíst alespoň uživatelské jméno a heslo (pocet >= 2) a uživatelské jméno odpovídá aktuálně přihlášenému uživateli, tak se do nového souboru topsecret_tmp.txt zapíše aktualizovaný řádek s vybranými předměty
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

