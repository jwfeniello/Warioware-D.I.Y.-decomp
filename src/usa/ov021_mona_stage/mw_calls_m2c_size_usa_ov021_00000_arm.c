/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MonaStage_OnCommand ov021_021e966c_usa_m2c
#define SetControlVisibility target_0200ea20
#define gScreens target_020c94f4
/* NAMES END */
#include "wwdiy/mona_stage.h"

void SetControlVisibility();

/* Hook onCommand: the microgame opens. Turns the light layer off and hides
 * the dark end of the corridor, the score and the torches. */
void MonaStage_OnCommand(MonaStage *stage) {
    int i;
    int j;

    gScreens[SCREEN_MAIN].layers &= ~STAGE_LAYER_BG1;
    gScreens[SCREEN_SUB].layers &= ~STAGE_LAYER_BG1;
    SetControlVisibility(&stage->corridorEnd, 0);
    j = 0;
    do {
        SetControlVisibility(&stage->scoreDigits[j], 0);
        j += 1;
    } while (j < MONA_SCORE_DIGITS);
    i = 0;
    do {
        SetControlVisibility(&stage->torches[i], 0);
        i += 1;
    } while (i < MONA_TORCHES);
}
