#include "dialogs.h"
#include "hiscores.h"
#include "main.h"
#include <stdio.h>

bool load_high_scores_file()
{
    PACKFILE *high_scores_file = pack_fopen(HIGH_SCORES_FILENAME, "r");
    
    if (high_scores_file != NULL)
    {
        int i;
        for (i = 0; i < ENTRIES_QUANTITY; ++i)
        {
            pack_fread(g_high_score_entries[i].name, MAX_HIGH_SCORE_NAME_LENGTH, high_scores_file);
            g_high_score_entries[i].score = pack_igetw(high_scores_file);
        }
        pack_fclose(high_scores_file);
        
        return true;
    }
    else return false;
}

bool save_high_scores_file()
{
    PACKFILE *high_scores_file = pack_fopen(HIGH_SCORES_FILENAME, "w");
    
    if (high_scores_file != NULL)
    {
        int i;
        for (i = 0; i < ENTRIES_QUANTITY; ++i)
        {
            pack_fwrite(g_high_score_entries[i].name, MAX_HIGH_SCORE_NAME_LENGTH, high_scores_file);
            pack_iputw(g_high_score_entries[i].score, high_scores_file);
        }
        pack_fclose(high_scores_file);
        
        return true;
    }
    else return false;
}

bool is_high_score_beat(int index, short new_score)
{
    return new_score <= g_high_score_entries[index].score;
}

void read_high_scores()
{
    if (!load_high_scores_file())
    {
        int i;
        for (i = 0; i < ENTRIES_QUANTITY; i++)
        {
            g_high_score_entries[i].score = 1000 + i * 1000;
            snprintf(g_high_score_entries[i].name, sizeof(g_high_score_entries[i].name), (char*)return_intl_string((INTL_ANONYMOUS_ID)));
        }
    }
}

void update_high_scores(int index, short new_score, char* new_name)
{
    g_high_score_entries[index].score = new_score;
    snprintf(g_high_score_entries[index].name, sizeof(g_high_score_entries[index].name), new_name);

    if (!save_high_scores_file())
    {
        render_save_error_dialog();
    }
}
