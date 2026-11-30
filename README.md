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

## Jak projekt spustit

1. Naklonujte repozitář nebo stáhněte zdrojové kódy.
2. Sestavte projekt přes CMake (ve Visual Studiu nebo přes terminál příkazy `cmake -B build` a `cmake --build build`).
3. Z kořenové složky repozitáře zkopírujte celou složku `databaze_testing` do složky, kde vznikl výsledný soubor `Elekronicky_Index.exe` (např. `out/build/x64-debug/` nebo `build/Debug/`).
4. Spusťte `Elekronicky_Index.exe` přímo ze složky buildu.
