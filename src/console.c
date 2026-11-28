#include "console.h"
#include "flags.h"
#include "intl.h"
#include "main.h"
#include <conio.h>
#include <stdio.h>

void print_pure_banner()
{
    clrscr();
    textbackground(GREEN);
    textcolor(WHITE); 
    cprintf((char*)return_intl_string(INTL_CONSOLE_HEADER_TEXT_ID));
    textcolor(LIGHTGRAY);
    textbackground(BLACK);
}

void greet()
{
    print_pure_banner();

    if (g_is_nosound_flag) printf((char*)return_intl_string(INTL_CONSOLE_NOSOUND_FLAG_USED_ID));

    printf((char*)return_intl_string(INTL_CONSOLE_LOADING_ID));
    sleep(1);
}

void print_gfx_mode_unsupported()
{
    printf((char*)return_intl_string(INTL_CONSOLE_GFX_MODE_UNSUPPORTED_ID));
}

void thank_for_game()
{
    print_pure_banner();
    printf((char*)return_intl_string(INTL_CONSOLE_THANK_YOU_FOR_PLAYING_ID));
}
