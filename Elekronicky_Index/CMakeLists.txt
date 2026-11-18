# CMakeList.txt: Projekt CMake pro Elekronicky_Index, sem přidejte logiku zdrojového
# kódu a definic specifickou pro projekt.
#
cmake_minimum_required (VERSION 3.10)

# Pokud je to podporováno, povolte Opětovné načítání za provozu pro kompilátory MSVC.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("Elekronicky_Index")

# Přidejte zdrojový kód ke spustitelnému souboru tohoto projektu.
add_executable (Elekronicky_Index "Elekronicky_Index.cpp" "Elekronicky_Index.h" "Funkce.cpp" "Funkce.h")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET Elekronicky_Index PROPERTY CXX_STANDARD 20)
endif()

# TODO: V případě potřeby přidejte testy a cíle instalace.
