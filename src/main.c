#include "console.h"
#include "dialogs.h"
#include "flags.h"
#include "game.h"
#include "hiscores.h"
#include "intro.h"
#include "main.h"
#include <stdio.h>

const int SCR_X = 640;
const int SCR_Y = 480;
const int COLOUR_DEPTH = 15;
const int MAX_ANIMS_PER_SECOND = 10;
const int MAX_CARDS_QUANTITY = 52;

void destroy_resources()
{
    stop_sample(g_card_click_sample);
    stop_sample(g_second_card_fail_sample);
    stop_sample(g_second_card_match_sample);
    destroy_sample(g_card_click_sample);
    destroy_sample(g_second_card_fail_sample);
    destroy_sample(g_second_card_match_sample);

    destroy_font(font);

    int i;
    for (i = 0; i < 9; i++)
    {
        destroy_bitmap(g_card_bitmaps[i]);
    }

    destroy_bitmap(g_buffer);

    free(g_cards);
}

void increment_frame()
{
    g_current_frame++;
    if (g_current_frame >= MAX_ANIMS_PER_SECOND)
    {
        g_current_frame = 0;
    }
}

void increment_speed()
{
    speed++;
}
END_OF_FUNCTION(increment_speed);

void load_resources()
{
    g_base_graphics = load_datafile("basegfx.dat");
    g_sound_effects = load_datafile("sfx.dat");

    load_card_bitmaps();

    font = load_font("font\\gfx.pcx", NULL, NULL);

    g_card_click_sample = g_sound_effects[2].dat;
    g_second_card_fail_sample = g_sound_effects[0].dat;
    g_second_card_match_sample = g_sound_effects[1].dat;
}

void close_program()
{
    fade_out_from_left(makecol(0, 0, 0));
    remove_int(increment_speed);
    destroy_resources();
    allegro_exit();
}

void handle_keyboard_state()
{
    int pressed_key = keypressed() ? readkey() : -1;
    g_pressed_key_char = pressed_key != -1 ? pressed_key & 0xFF : ' ';

    g_previous_pressed_key = g_current_pressed_key;
    g_current_pressed_key = pressed_key >> 8;
}

void init_variables()
{
    g_is_playing = false;
    g_dialog_id = 0;
    memset(g_selected_skin, 0, sizeof(g_selected_skin));

    g_cards_quantity = MAX_CARDS_QUANTITY;
    g_card_rows = 6;

    g_current_frame = 0;
    speed = 0;
}

bool init_program()
{
    init_variables();

    LOCK_VARIABLE(speed);
    LOCK_FUNCTION(increment_speed);

    srand(time(NULL));
    allegro_init();
    install_keyboard();

    set_color_depth(COLOUR_DEPTH);
    if (set_gfx_mode(GFX_AUTODETECT, SCR_X, SCR_Y, 0, 0))
    {
        set_gfx_mode(GFX_TEXT, 0, 0, 0, 0);
        print_gfx_mode_unsupported();
        return false;
    }
    gui_fg_color = makecol(255, 170, 170);
    gui_mg_color = makecol(128, 128, 128);
    gui_bg_color = makecol(255, 255, 255);

    load_resources();
    read_high_scores();

    g_buffer = create_bitmap(SCR_X, SCR_Y);

    if (!g_is_nosound_flag) install_sound(DIGI_AUTODETECT, MIDI_NONE, "");

    install_timer();
    install_int_ex(increment_speed, BPS_TO_TIMER(MAX_ANIMS_PER_SECOND));

    install_mouse();
    unscare_mouse();

    return true;
}

void render_menu_frame()
{
    draw_intro_frame();

    switch (g_dialog_id)
    {
        case 0:
            render_main_menu();
            break;
        case 1:
            render_difficulty_level_menu();
            break;
        case 2:
            render_change_skin_menu();
            break;
        default:
            break;
    }
}

void validate_args(int argc, char *argv[])
{
    g_is_nosound_flag = false;
    g_is_polish_flag = false;

    int i;
    for (i = 0; i < argc; i++)
    {
        if (strcmp(argv[i], "/nosound") == 0)
        {
            g_is_nosound_flag = true;
        }
        else if (strcmp(argv[i], "/polish") == 0)
        {
            g_is_polish_flag = true;
        }
    }
}

void fade_out_from_left(int colour)
{
    clear_to_color(g_buffer, colour);

    int pixels_per_draw = 64;
    int max_iterations = SCR_X / pixels_per_draw;

    int x;
    for (x = 0; x <= max_iterations; x++)
    {
        rest(25);

        blit(g_buffer, screen, 0, 0, x * pixels_per_draw, 0, pixels_per_draw, SCR_Y);
    }
}

void load_card_bitmaps()
{
    char card_bitmap_file_path[64];
    int card_bitmaps_quantity = MAX_CARDS_QUANTITY / 2 + 1;

    int i;
    for (i = 0; i < card_bitmaps_quantity; i++)
    {
        if (strcmp(g_selected_skin, "") == 0)
        {
            g_card_bitmaps[i] = g_base_graphics[i].dat;
        }
        else
        {
            snprintf(
                card_bitmap_file_path,
                sizeof(card_bitmap_file_path), i == 0 ? "%s\\%s\\CARDBACK.bmp" : "%s\\%s\\CARD%d.bmp",
                SKINS_DIRECTORY,
                g_selected_skin,
                i
            );

            g_card_bitmaps[i] = access(card_bitmap_file_path, F_OK) == 0 ? load_bitmap(card_bitmap_file_path, default_palette) : g_base_graphics[i].dat;
        }
    }
}

int main(int argc, char *argv[])
{
    validate_args(argc, argv);
    greet();

    if (!init_program()) return 1;

    while (!g_program_quit_called || g_is_playing)
    {
        handle_keyboard_state();
        while (key[KEY_ESC]) g_is_playing = false;
        clear_keybuf();

        while (speed > 0)
        {
            speed--;
            increment_frame();
        }

        if (g_is_playing)
        {
            if (g_is_frozen == false || g_current_frame == MAX_ANIMS_PER_SECOND / 2)
            {
                g_is_frozen = false;

                if (!draw_game_frame())
                {
                    g_is_playing = false;
                }
            }
        }
        else
        {
            render_menu_frame();
        }
    }

    close_program();
    thank_for_game();
    return 0;
}
END_OF_MAIN();
