#include "dialogs.h"
#include "flags.h"
#include "game.h"
#include "hiscores.h"
#include "intl.h"
#include "main.h"
#include <dirent.h>
#include <stdio.h>

char *change_skin_listbox_getter(int index, int *list_size)
{
    int count = 1;

    struct dirent *entry;

    DIR *skin_directory = opendir(SKINS_DIRECTORY);
    if (skin_directory != NULL)
    {
        while ((entry = readdir(skin_directory)) != NULL)
        {
            if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0 || entry->d_type != DT_DIR) continue;

            count++;
        }
    }
    closedir(skin_directory);

    char *strings[count];
    strings[0] = (char*)malloc(13 * sizeof(char));
    strings[0] = (char*)return_intl_string(INTL_CHANGE_SKIN_MENU_DEFAULT_ID);
    count = 1;

    skin_directory = opendir(SKINS_DIRECTORY);
    if (skin_directory != NULL)
    {
        while ((entry = readdir(skin_directory)) != NULL)
        {
            if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0 || entry->d_type != DT_DIR) continue;

            strings[count] = (char*)malloc(13 * sizeof(char));
            strings[count] = strdup(entry->d_name);
            count++;
        }
    }
    closedir(skin_directory);

    if (index < 0)
    {
        *list_size = count;
        return NULL;
    }
    else
    {
        return strings[index]; 
    }
}

void validate_change_skin_selection(int response, int selected_index)
{
    switch (response)
    {
        case 1:
            snprintf(g_selected_skin, sizeof(g_selected_skin), selected_index == 0 ? "" : change_skin_listbox_getter(selected_index, NULL));
            load_card_bitmaps();

            g_dialog_id = 0;
            break;
        case 2:
        case -1:
            g_dialog_id = 0;
            break;
        default:
            break;
    }
}

int validate_difficulty_level_selection(int response)
{
    switch (response)
    {
        case 0:
            g_cards_quantity = 14;
            g_card_rows = 4;
            g_first_row_y = 110;
            g_first_and_last_row_first_card_x = 232;
            g_inner_row_first_card_x = 200;

            start_round();
            break;
        case 1:
            g_cards_quantity = 28;
            g_card_rows = 5;
            g_first_row_y = 73;
            g_first_and_last_row_first_card_x = 168;
            g_inner_row_first_card_x = 136;

            start_round();
            break;
        case 2:
            g_cards_quantity = MAX_CARDS_QUANTITY;
            g_card_rows = 6;
            g_first_row_y = 36;
            g_first_and_last_row_first_card_x = 72;
            g_inner_row_first_card_x = 40;

            start_round();
            break;
        case 3:
        case -1:
            g_dialog_id = 0;
            break;
    }

    return response;
}

void validate_main_menu_selection(int response)
{
    switch (response)
    {
        case 0:
            g_dialog_id = 1;
            break;
        case 1:
            g_dialog_id = 2;
            break;
        case 2:
            g_is_polish_flag = !g_is_polish_flag;
            break;
        case 3:
        case -1:
            g_program_quit_called = true;
            break;
    }
}

bool validate_new_high_score_dialog_selection(int response)
{
    switch (response)
    {
        case 3:
            update_high_scores(g_selected_difficulty_level, g_player_score, g_high_score_name);
            return false;
        case 4:
        case -1:
            return false;
        default:
            return true;
    }
}

void render_change_skin_menu()
{
    DIALOG change_skin_dialog[] =
    {
        {d_text_list_proc, 245, 180, 150, 175, 0, 0, 0, 0, 0, 0, (void*)change_skin_listbox_getter, NULL, NULL},
        {d_button_proc, 245, 380, 65, 25, 0, 0, 13, D_EXIT, 0, 0, (char*)return_intl_string(INTL_DIALOG_OK_ID), NULL, NULL},
        {d_button_proc, 330, 380, 65, 25, 0, 0, 27, D_EXIT, 0, 0, (char*)return_intl_string(INTL_DIALOG_CANCEL_ID), NULL, NULL},
        {NULL, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL}
    };
    set_dialog_color(change_skin_dialog, gui_fg_color, gui_bg_color);

    int selection = do_dialog(change_skin_dialog, 0);
    validate_change_skin_selection(selection, change_skin_dialog[0].d1);
}

void render_difficulty_level_menu()
{
    DIALOG difficulty_level_dialog[] =
    {
        {d_button_proc, 245, 230, 150, 25, 0, 0, '1', D_EXIT, 0, 0, (char*)return_intl_string(INTL_DIFFICULTY_MENU_EASY_ID), NULL, NULL},
        {d_button_proc, 245, 280, 150, 25, 0, 0, '2', D_EXIT, 0, 0, (char*)return_intl_string(INTL_DIFFICULTY_MENU_MEDIUM_ID), NULL, NULL},
        {d_button_proc, 245, 330, 150, 25, 0, 0, '3', D_EXIT, 0, 0, (char*)return_intl_string(INTL_DIFFICULTY_MENU_HARD_ID), NULL, NULL},
        {d_button_proc, 245, 380, 150, 25, 0, 0, 27, D_EXIT, 0, 0, (char*)return_intl_string(INTL_DIALOG_CANCEL_ID), NULL, NULL},
        {NULL, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL}
    };
    set_dialog_color(difficulty_level_dialog, gui_fg_color, gui_bg_color);

    int selection = do_dialog(difficulty_level_dialog, 0);
    g_selected_difficulty_level = validate_difficulty_level_selection(selection);
}

void render_main_menu()
{
    DIALOG main_menu_dialog[] =
    {
        {d_button_proc, 245, 230, 150, 25, 0, 0, return_intl_main_menu_hotkey(0), D_EXIT, 0, 0, (char*)return_intl_string(INTL_MAIN_MENU_NEW_GAME_ID), NULL, NULL},
        {d_button_proc, 245, 280, 150, 25, 0, 0, return_intl_main_menu_hotkey(1), D_EXIT, 0, 0, (char*)return_intl_string(INTL_MAIN_MENU_CHANGE_SKIN_ID), NULL, NULL},
        {d_button_proc, 245, 330, 150, 25, 0, 0, return_intl_main_menu_hotkey(2), D_EXIT, 0, 0, (char*)return_intl_string(INTL_MAIN_MENU_ANOTHER_LANGUAGE_ID), NULL, NULL},
        {d_button_proc, 245, 380, 150, 25, 0, 0, return_intl_main_menu_hotkey(3), D_EXIT, 0, 0, (char*)return_intl_string(INTL_MAIN_MENU_QUIT_GAME_ID), NULL, NULL},
        {NULL, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL}
    };
    set_dialog_color(main_menu_dialog, gui_fg_color, gui_bg_color);

    int selection = do_dialog(main_menu_dialog, 0);
    validate_main_menu_selection(selection);
}

bool render_new_high_score_dialog()
{
    snprintf(g_high_score_name, sizeof(g_high_score_name), (char*)return_intl_string(INTL_ANONYMOUS_ID));

    DIALOG new_high_score_dialog[] =
    {
        {d_box_proc, 0, 0, 254, 114, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL},
        {d_ctext_proc, 127, 5, 0, 0, 0, 0, 0, 0, 0, 0, (char*)return_intl_string(INTL_NEW_RECORD_ENTER_YOUR_NAME_ID), NULL, NULL},
        {d_edit_proc, 23, 39, 210, 25, 0, 0, 0, 0, sizeof(g_high_score_name) - 1, 0, g_high_score_name, NULL, NULL},
        {d_button_proc, 23, 76, 90, 25, 0, 0, 13, D_EXIT, 0, 0, (char*)return_intl_string(INTL_DIALOG_OK_ID), NULL, NULL},
        {d_button_proc, 143, 76, 90, 25, 0, 0, 27, D_EXIT, 0, 0, (char*)return_intl_string(INTL_DIALOG_CANCEL_ID), NULL, NULL},
        {NULL, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL}
    };
    set_dialog_color(new_high_score_dialog, gui_fg_color, gui_bg_color);
    centre_dialog(new_high_score_dialog);

    int selection = do_dialog(new_high_score_dialog, 2);
    return validate_new_high_score_dialog_selection(selection);
}

void render_save_error_dialog()
{
    DIALOG save_error_dialog[] =
    {
        {d_box_proc, 0, 0, 254, 77, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL},
        {d_ctext_proc, 127, 5, 0, 0, 0, 0, 0, 0, 0, 0, (char*)return_intl_string(INTL_SAVE_ERROR_ID), NULL, NULL},
        {d_button_proc, 82, 39, 90, 25, 0, 0, 13, D_EXIT, 0, 0, (char*)return_intl_string(INTL_DIALOG_OK_ID), NULL, NULL},
        {NULL, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL}
    };
    set_dialog_color(save_error_dialog, gui_fg_color, gui_bg_color);
    centre_dialog(save_error_dialog);

    do_dialog(save_error_dialog, 2);
}
