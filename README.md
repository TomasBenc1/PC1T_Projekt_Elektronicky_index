# Elektronický index

Konzolová aplikace v jazyce C++ pro správu studijních výsledků, přehled předmětů a hodnocení studentů.

## Hlavní funkce
- Přihlášení uživatele
- Načítání a ukládání dat z textové databáze
- Výpis zapsaných předmětů a získaných bodů
- Automatický výpočet výsledné známky a studijního průměru

## Struktura projektu
`Elekronicky_Index.cpp` / `.h` – vstupní bod programu a hlavní řídicí logika
`Funkce.cpp` / `.h` – pomocné funkce pro práci se soubory, výpočty a výpisy
`Databaze_testovani/` – testovací textové soubory s daty (`databaze.txt`, `topsecret.txt`)
`CMakeLists.txt` – konfigurace sestavení projektu přes CMake
