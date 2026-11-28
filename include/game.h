#include <stdbool.h>

extern const int CARD_L;
extern const int CARD_H;
extern const int PIXELS_BETWEEN_CARDS_X;
extern const int PIXELS_BETWEEN_CARDS_Y;
extern const char CARD_CHARS[52];

bool draw_game_frame();
void start_round();
