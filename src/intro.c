#include "hiscores.h"
#include "intro.h"
#include "intl.h"
#include "main.h"

char* return_selected_skin_name()
{
    if (strcmp(g_selected_skin, "") == 0)
    {
        return (char*)return_intl_string(INTL_CHANGE_SKIN_MENU_DEFAULT_ID);
    }
    else
    {
        return g_selected_skin;
    }
}

void draw_logo_and_cards()
{
    draw_sprite(g_buffer, g_base_graphics[27].dat, 116, 16);
    draw_sprite(g_buffer, g_card_bitmaps[3], 8, 144);
    draw_sprite(g_buffer, g_card_bitmaps[11], 64, 144);
    draw_sprite(g_buffer, g_card_bitmaps[24], SCR_X - 112, 144);
    draw_sprite(g_buffer, g_card_bitmaps[15], SCR_X - 56, 144);
    draw_sprite(g_buffer, g_card_bitmaps[0], SCR_X - 56, 218);
}

void print_high_scores()
{
    textprintf_centre_ex(g_buffer, font, SCR_X / 2 + 1, 131, gui_mg_color, -1, (char*)return_intl_string(INTL_HIGH_SCORES_HEADER_ID));
    textprintf_centre_ex(g_buffer, font, SCR_X / 2, 130, gui_bg_color, -1, (char*)return_intl_string(INTL_HIGH_SCORES_HEADER_ID));
    textprintf_centre_ex(g_buffer, font, SCR_X / 2 + 1, 156, gui_mg_color, -1, (char*)return_intl_string(INTL_DIFFICULTY_RECORD_EASY_ID), g_high_score_entries[0].score, g_high_score_entries[0].name);
    textprintf_centre_ex(g_buffer, font, SCR_X / 2, 155, gui_bg_color, -1, (char*)return_intl_string(INTL_DIFFICULTY_RECORD_EASY_ID), g_high_score_entries[0].score, g_high_score_entries[0].name);
    textprintf_centre_ex(g_buffer, font, SCR_X / 2 + 1, 181, gui_mg_color, -1, (char*)return_intl_string(INTL_DIFFICULTY_RECORD_MEDIUM_ID), g_high_score_entries[1].score, g_high_score_entries[1].name);
    textprintf_centre_ex(g_buffer, font, SCR_X / 2, 180, gui_bg_color, -1, (char*)return_intl_string(INTL_DIFFICULTY_RECORD_MEDIUM_ID), g_high_score_entries[1].score, g_high_score_entries[1].name);
    textprintf_centre_ex(g_buffer, font, SCR_X / 2 + 1, 206, gui_mg_color, -1, (char*)return_intl_string(INTL_DIFFICULTY_RECORD_HARD_ID), g_high_score_entries[2].score, g_high_score_entries[2].name);
    textprintf_centre_ex(g_buffer, font, SCR_X / 2, 205, gui_bg_color, -1, (char*)return_intl_string(INTL_DIFFICULTY_RECORD_HARD_ID), g_high_score_entries[2].score, g_high_score_entries[2].name);
}

void print_legal_notice()
{
    textprintf_ex(g_buffer, font, 9, 425, gui_mg_color, -1, INTL_COPYRIGHT);
    textprintf_ex(g_buffer, font, 8, 424, gui_bg_color, -1, INTL_COPYRIGHT);
    textprintf_ex(g_buffer, font, 9, 443, gui_mg_color, -1, (char*)return_intl_string(INTL_LICENCE_NOTICE_LINE_1_ID));
    textprintf_ex(g_buffer, font, 8, 442, gui_bg_color, -1, (char*)return_intl_string(INTL_LICENCE_NOTICE_LINE_1_ID));
    textprintf_ex(g_buffer, font, 9, 461, gui_mg_color, -1, (char*)return_intl_string(INTL_LICENCE_NOTICE_LINE_2_ID));
    textprintf_ex(g_buffer, font, 8, 460, gui_bg_color, -1, (char*)return_intl_string(INTL_LICENCE_NOTICE_LINE_2_ID));
}

void print_select_difficulty_level_header()
{
    textprintf_centre_ex(g_buffer, font, SCR_X / 2 + 1, 156, gui_mg_color, -1, (char*)return_intl_string(INTL_SELECT_DIFFICULTY_LEVEL_ID));
    textprintf_centre_ex(g_buffer, font, SCR_X / 2, 155, gui_bg_color, -1, (char*)return_intl_string(INTL_SELECT_DIFFICULTY_LEVEL_ID));
}

void print_select_skin_header()
{
    textprintf_centre_ex(g_buffer, font, SCR_X / 2 + 1, 156, gui_mg_color, -1, (char*)return_intl_string(INTL_SELECT_SKIN_ID));
    textprintf_centre_ex(g_buffer, font, SCR_X / 2, 155, gui_bg_color, -1, (char*)return_intl_string(INTL_SELECT_SKIN_ID));
}

void print_selected_skin_name()
{
    textprintf_ex(g_buffer, font, 9, 106, gui_mg_color, -1, (char*)return_intl_string(INTL_SELECTED_SKIN_ID), return_selected_skin_name());
    textprintf_ex(g_buffer, font, 8, 105, gui_bg_color, -1, (char*)return_intl_string(INTL_SELECTED_SKIN_ID), return_selected_skin_name());
}

void draw_intro_frame()
{
    show_mouse(NULL);
    clear_to_color(g_buffer, gui_fg_color);

    draw_logo_and_cards();

    print_selected_skin_name();

    switch (g_dialog_id)
    {
        case 1:
            print_select_difficulty_level_header();
            break;
        case 2:
            print_select_skin_header();
            break;
        default:
            print_high_scores();
            break;
    }

    print_legal_notice();

    blit(g_buffer, screen, 0, 0, 0, 0, SCR_X, SCR_Y);
    clear_keybuf();
}
