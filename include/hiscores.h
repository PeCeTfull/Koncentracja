#include "intl.h"
#include <stdbool.h>

#define ENTRIES_QUANTITY            3
#define HIGH_SCORES_FILENAME        "HISCORES.DAT"
#define MAX_HIGH_SCORE_NAME_LENGTH  20

struct HighScoreEntry
{
    short score;
    char name[MAX_HIGH_SCORE_NAME_LENGTH];
};

struct HighScoreEntry g_high_score_entries[ENTRIES_QUANTITY];

char g_high_score_name[MAX_HIGH_SCORE_NAME_LENGTH];

bool is_high_score_beat(int, short);
void read_high_scores();
void update_high_scores(int, short, char*);
