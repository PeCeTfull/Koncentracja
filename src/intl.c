#include "flags.h"
#include "intl.h"

char intl_main_menu_hotkey_en[] = { 'n', 'c', 'p', 'q' };

char intl_main_menu_hotkey_pl[] = { 'n', 'z', 'e', 'w' };

char* intl_strings_en[] = {
    "Anonymous",
    "<default>",
    "ERROR: 640x480 with 16-bit colour palette mode unsupported!\n",
    " Koncentracja 1.0 | By PeCeT_full | Licence: MIT | More in Readme.txt           \n",
    "Loading...\n",
    "Flag /nosound used. The game will function without sound.\n",
    "Thank you for playing!\n",
    "Cancel",
    "OK",
    "&1. Easy",
    "&2. Medium",
    "&3. Hard",
    "Easy: %d (%s)",
    "Medium: %d (%s)",
    "Hard: %d (%s)",
    "HIGH SCORES",
    "This game is published under The MIT License. More information can be found",
    "in the Licence.txt file included with the application.",
    "Po &polsku proszę!",
    "&Change skin",
    "&New game",
    "&Quit game",
    "New record! Enter your name.",
    "Save error!",
    "Score: %d",
    "Select difficulty level:",
    "Select skin:",
    "Selected skin: %s",
    "F1 - key legend, Esc - game abort"
};

char* intl_strings_pl[] = {
    "Anonim",
    "<domyślna>",
    "B\235\244D: Tryb 640x480 z 16-bitow\245 palet\245 kolor\242w nieobs\210ugiwany!\n",
    " Koncentracja 1.0 | Autor: PeCeT_full | Licencja: MIT | Wi\251cej w Czytajto.txt   \n",
    "\235adowanie...\n",
    "U\276yto flagi /nosound. Gra b\251dzie funkcjonowa\206 bez d\253wi\251ku.\n",
    "Dzi\251kuj\251 za gr\251!\n",
    "Anuluj",
    "OK",
    "&1. Łatwy",
    "&2. Średni",
    "&3. Trudny",
    "Łatwy: %d (%s)",
    "Średni: %d (%s)",
    "Trudny: %d (%s)",
    "NAJWYŻSZE WYNIKI",
    "Ta gra jest publikowana na zasadach licencji MIT. Więcej informacji znajduje się",
    "w pliku Licence.txt dołączonym do aplikacji.",
    "&English, please!",
    "&Zmień skórkę",
    "&Nowa gra",
    "&Wyjdź z gry",
    "Nowy rekord! Wpisz swoje imię.",
    "Błąd zapisu!",
    "Wynik: %d",
    "Wybierz poziom trudności:",
    "Wybierz skórkę:",
    "Wybrana skórka: %s",
    "F1 - legenda klawiszy, Esc - przerwanie rozgrywki"
};

char return_intl_main_menu_hotkey(short id)
{
    return g_is_polish_flag ? intl_main_menu_hotkey_pl[id] : intl_main_menu_hotkey_en[id];
}

char* return_intl_string(short id)
{
    return g_is_polish_flag ? intl_strings_pl[id] : intl_strings_en[id];
}
