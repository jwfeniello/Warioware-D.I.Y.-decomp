/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTvGameOverSet ov026_021ebe70_usa_fields
#define SetControlVisibility target_0200ea20
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
/* NAMES END */
#include "wwdiy/tv_stage.h"

extern void LoadSceneBackgroundCharData();
extern void LoadTileResourceAt();
extern void SetControlVisibility();

/* Hides the sprites of the set (the score's digits twice, as the original
 * does; the dials and the message stay as they are) and shows the "Gameover"
 * pictures, which contain the whole set switched off. */
void ShowTvGameOverSet(TvStage *stage)
{
    int i;

    STAGE_BG_PRIORITY(SCREEN_SUB, 2) = 1;
    SetControlVisibility(&stage->emblem, 0);
    i = 0;
    do {
        SetControlVisibility(&stage->mustache[i], 0);
        SetControlVisibility(&stage->speakers[i], 0);
        i = i + 1;
    } while (i < 2);
    SetControlVisibility(&stage->scoreBox, 0);
    i = 0;
    do {
        SetControlVisibility(&stage->scoreDigits[i], 0);
        i = i + 1;
    } while (i < TV_SCORE_DIGITS);
    if (stage->series != TV_SERIES_NONE) {
        SetControlVisibility(&stage->plate, 0);
    }
    i = 0;
    do {
        SetControlVisibility(&stage->scoreDigits[i], 0);
        i = i + 1;
    } while (i < TV_SCORE_DIGITS);
    LoadSceneBackgroundCharData(STAGE_MAIN_BG2, gTvGameOverMainChars[stage->style], 0, 1);
    LoadTileResourceAt(&gMainBg2, 0, &stage->gameOverMain);
    LoadSceneBackgroundCharData(STAGE_SUB_BG2, gTvGameOverSubChars[stage->style], 0, 1);
    LoadTileResourceAt(&gSubBg2, 0, &stage->gameOverSub);
}
