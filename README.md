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
Hesla jsou uložena v topsecret.txt
### Varianta A: Spuštění již sestavené aplikace (nejrychlejší)
1. Stáhněte celou složku `index` z github repo.
2. Přejděte do složky `index/src/build/x64/` a spusťte soubor `Elekronicky_Index.exe`.

### Varianta B: Vlastní sestavení ze zdrojových kódů
1. Naklonujte repozitář nebo stáhněte zdrojové kódy do kořenové složky `index`.
2. Vytvořte potřebnou adresářovou strukturu pro sestavení: uvnitř složky `index/src` vytvořte složku `build` a v ní podsložku `x64` (výsledná cesta `index/src/build/x64/`).
3. Sestavte projekt přes CMake (ve Visual Studiu nebo přes terminál ze složky `index/src` příkazy `cmake -B build/x64` a `cmake --build build/x64`) a umístěte výsledný soubor `Elekronicky_Index.exe` přímo do složky `index/src/build/x64/`.
4. V kořenové složce `index/` mějte připravenou složku `Databaze_testovani` i s jejím obsahem (`databaze.txt`, `topsecret.txt`).
5. Přejděte do složky `index/src/build/x64/` a spusťte `Elekronicky_Index.exe` přímo z této složky.
