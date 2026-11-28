#include <allegro.h>
#include <stdbool.h>

#define SKINS_DIRECTORY  ".\\SKINS"

extern const int SCR_X;
extern const int SCR_Y;
extern const int COLOUR_DEPTH;
extern const int MAX_ANIMS_PER_SECOND;
extern const int MAX_CARDS_QUANTITY;

struct CardProperties
{
    int x;
    int y;
    int number;
    bool is_revealed;
    bool is_destroyed;
};

DATAFILE *g_base_graphics;
DATAFILE *g_sound_effects;
BITMAP *g_card_bitmaps[27];
SAMPLE *g_card_click_sample;
SAMPLE *g_second_card_fail_sample;
SAMPLE *g_second_card_match_sample;
BITMAP *g_buffer;

struct CardProperties *g_cards;

bool g_is_playing;
short g_dialog_id;
int g_selected_difficulty_level;
char g_selected_skin[12];

int g_cards_quantity;
int g_card_rows;
int g_first_row_y;
int g_first_and_last_row_first_card_x;
int g_inner_row_first_card_x;

short g_current_frame;
bool g_is_frozen;
char g_pressed_key_char;
int g_previous_pressed_key;
int g_current_pressed_key;
short g_previous_mouse_state;
short g_current_mouse_state;
short g_player_score;
bool g_program_quit_called;

volatile long speed;

void fade_out_from_left(int);
void load_card_bitmaps();
