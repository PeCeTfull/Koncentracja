#include "dialogs.h"
#include "game.h"
#include "hiscores.h"
#include "intl.h"
#include "main.h"
#include <conio.h>
#include <math.h>
#include <stdio.h>

const int CARD_L = 48;
const int CARD_H = 66;
const int PIXELS_BETWEEN_CARDS_X = 16;
const int PIXELS_BETWEEN_CARDS_Y = 8;
const char CARD_CHARS[52] = "qwertyuiopasdfghjklzxcvbnmQWERTYUIOPASDFGHJKLZXCVBNM";

int g_table_colour;

bool g_is_key_legend_active = false;

bool check_click(int obj_x, int obj_y, int obj_l, int obj_h)
{
    return mouse_x >= obj_x && mouse_x <= obj_l && mouse_y >= obj_y && mouse_y <= obj_h && mouse_b == 1;
}

bool check_if_two_cards_selected(int revealed_card_ids[])
{
    return revealed_card_ids[0] > -1 && revealed_card_ids[1] > -1;
}

bool check_if_two_cards_match(int revealed_card_ids[])
{
    return check_if_two_cards_selected(revealed_card_ids) && g_cards[revealed_card_ids[0]].number == g_cards[revealed_card_ids[1]].number;
}

int count_card_number_occurences(int number)
{
    int count = 0;

    int i;
    for (i = 0; i < g_cards_quantity; i++)
    {
        if (g_cards[i].number == number) count++;
    }

    return count;
}

void enable_short_freeze()
{
    g_current_frame = 0;
    g_is_frozen = true;
}

void handle_key_f1_press()
{
    if (g_previous_pressed_key != g_current_pressed_key && g_current_pressed_key == KEY_F1)
    {
        g_is_key_legend_active = !g_is_key_legend_active;
    }
}

void handle_mouse_state()
{
    g_previous_mouse_state = g_current_mouse_state;

    if (mouse_b & 1)
    {
        g_current_mouse_state = 1;
    }
    else if (mouse_b & 2)
    {
        g_current_mouse_state = 2;
    }
    else
    {
        g_current_mouse_state = 0;
    }
}

void handle_two_cards_selection(int revealed_card_ids[])
{
    g_player_score++;

    if (check_if_two_cards_match(revealed_card_ids) == true)
    {
        g_cards[revealed_card_ids[0]].is_destroyed = g_cards[revealed_card_ids[1]].is_destroyed = true;
    }

    int i;
    for (i = 0; i < g_cards_quantity; i++)
    {
        g_cards[i].is_revealed = false;
    }

    enable_short_freeze();
}

void play_valid_card_reveal_sample(int revealed_card_ids[])
{
    if (check_if_two_cards_match(revealed_card_ids))
    {
        select_mouse_cursor(MOUSE_CURSOR_BUSY);
        play_sample(g_second_card_match_sample, 255, 127, 1000, 0);
    }
    else if (check_if_two_cards_selected(revealed_card_ids))
    {
        select_mouse_cursor(MOUSE_CURSOR_BUSY);
        play_sample(g_second_card_fail_sample, 255, 127, 1000, 0);
    }
    else
    {
        play_sample(g_card_click_sample, 255, 127, 1000, 0);
    }
}

void print_labels(bool is_every_card_destroyed)
{
    textprintf_ex(g_buffer, font, 9, 9, gui_mg_color, -1, (char*)return_intl_string(INTL_SCORE_ID), g_player_score);
    textprintf_ex(g_buffer, font, 8, 8, is_every_card_destroyed ? gui_fg_color : gui_bg_color, -1, (char*)return_intl_string(INTL_SCORE_ID), g_player_score);
    textprintf_right_ex(g_buffer, font, 633, 9, gui_mg_color, -1, (char*)return_intl_string(INTL_TOP_RIGHT_KEY_INSTRUCTIONS_ID));
    textprintf_right_ex(g_buffer, font, 632, 8, gui_bg_color, -1, (char*)return_intl_string(INTL_TOP_RIGHT_KEY_INSTRUCTIONS_ID));
}

void return_two_revealed_card_ids(int revealed_card_ids[])
{
    int i;
    short j = 0;
    for (i = 0; i < g_cards_quantity; i++)
    {
        if (j == 2) break;
        
        if (g_cards[i].is_revealed == true)
        {
            revealed_card_ids[j] = i;
            j++;
        }
    }
}

void return_new_numbers()
{
    int i;
    for (i = 0; i < g_cards_quantity; i++)
    {
        do
        {
            g_cards[i].number = rand() % (g_cards_quantity / 2) + 1;
        }
        while (count_card_number_occurences(g_cards[i].number) > 2);
    }
}

void set_coordinates()
{
    float average_card_quantity = 1.0f * g_cards_quantity / g_card_rows;
    int first_last_row_card_quantity = floor(average_card_quantity);
    int inner_row_card_quantity = ceil(average_card_quantity);

    int current_row = 0;

    int x = 0;
    while (x < g_cards_quantity)
    {
        int first_card_x = current_row == 0 || current_row == g_card_rows - 1 ? g_first_and_last_row_first_card_x : g_inner_row_first_card_x;

        int y;
        for (y = 0; current_row == 0 || current_row == g_card_rows - 1 ? y < first_last_row_card_quantity : y < inner_row_card_quantity; y++)
        {
            g_cards[x].x = first_card_x + y * CARD_L + y * PIXELS_BETWEEN_CARDS_X;
            g_cards[x].y = g_first_row_y + current_row * CARD_H + current_row * PIXELS_BETWEEN_CARDS_Y;

            x++;
        }

        current_row++;
    }
}

void arrange_cards()
{
    g_cards = (struct CardProperties*)calloc(g_cards_quantity, sizeof(struct CardProperties));
    return_new_numbers();
    set_coordinates();
}

void claim_card_reveal(int card_index, int revealed_card_ids[])
{
    g_cards[card_index].is_revealed = true;

    return_two_revealed_card_ids(revealed_card_ids);
    play_valid_card_reveal_sample(revealed_card_ids);
}

void draw_card_if_applicable(int card_index, int revealed_card_ids[])
{
    if (g_cards[card_index].is_destroyed == true) return;

    int current_card_l = g_cards[card_index].x + CARD_L;
    int current_card_h = g_cards[card_index].y + CARD_H;

    if (g_pressed_key_char == CARD_CHARS[card_index] && g_cards[card_index].is_revealed == false)
    {
        claim_card_reveal(card_index, revealed_card_ids);
    }
    else if (g_previous_mouse_state != g_current_mouse_state)
    {
        bool is_clicked = check_click(g_cards[card_index].x, g_cards[card_index].y, current_card_l, current_card_h);
        if (is_clicked && g_cards[card_index].is_revealed == false)
        {
            claim_card_reveal(card_index, revealed_card_ids);
        }
    }

    draw_sprite(g_buffer, g_cards[card_index].is_revealed == true ? g_card_bitmaps[g_cards[card_index].number] : g_card_bitmaps[0], g_cards[card_index].x, g_cards[card_index].y);

    if (g_is_key_legend_active)
    {
        textprintf_ex(g_buffer, font, g_cards[card_index].x + 1, g_cards[card_index].y + 1, gui_mg_color, gui_fg_color, "%c", CARD_CHARS[card_index]);
        textprintf_ex(g_buffer, font, g_cards[card_index].x, g_cards[card_index].y, gui_bg_color, -1, "%c", CARD_CHARS[card_index]);
    }
}

bool draw_game_frame()
{
    show_mouse(NULL);
    select_mouse_cursor(MOUSE_CURSOR_ARROW);

    int revealed_card_ids[] = {-1, -1};
    return_two_revealed_card_ids(revealed_card_ids);

    if (check_if_two_cards_selected(revealed_card_ids))
    {
        handle_two_cards_selection(revealed_card_ids);
        return true;
    }

    handle_mouse_state();
    handle_key_f1_press();

    clear_to_color(g_buffer, g_table_colour);

    bool is_every_card_revealed = true;
    bool is_every_card_destroyed = true;
    int c;
    for (c = 0; c < g_cards_quantity; c++)
    {
        draw_card_if_applicable(c, revealed_card_ids);

        if (g_cards[c].is_revealed == false)
        {
            is_every_card_revealed = false;
        }
    }

    for (c = 0; c < g_cards_quantity; c++)
    {
        if (g_cards[c].is_destroyed == false)
        {
            is_every_card_destroyed = false;
        }
    }

    print_labels(is_every_card_destroyed);

    if (!is_every_card_destroyed)
    {
        show_mouse(g_buffer);
    }

    blit(g_buffer, screen, 0, 0, 0, 0, SCR_X, SCR_Y);

    if (is_every_card_destroyed)
    {
        return is_high_score_beat(g_selected_difficulty_level, g_player_score) ? render_new_high_score_dialog() : false;
    }
    else return true;
}

void start_round()
{
    g_is_playing = true;
    g_dialog_id = 0;

    g_is_frozen = false;
    g_previous_pressed_key = 0;
    g_current_pressed_key = 0;
    g_previous_mouse_state = 0;
    g_current_mouse_state = 0;
    g_player_score = 0;

    arrange_cards();

    g_table_colour = makecol(0, 96, 0);
    fade_out_from_left(g_table_colour);
}
