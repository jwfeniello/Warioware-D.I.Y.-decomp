/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MonaStage_OnGameOver ov021_021eb490_usa_m2c_sweep_sp2p4_natural_o2p
#define SetControlVisibility target_0200ea20
#define PlaySoundIfEnabled target_02005b84
#define MonaStage_SlideBannerIn target_021ecd9c
/* NAMES END */
#include "wwdiy/mona_stage.h"

void PlaySoundIfEnabled();
void SetControlVisibility();
void MonaStage_SlideBannerIn();

/* Hook onGameOver: slides the "GAME OVER" banner in over the dark
 * corridor. */
void MonaStage_OnGameOver(MonaStage *stage) {
    int i;

    gStageDisplay.main.priority[0] = 0;
    gStageDisplay.main.priority[1] = 1;
    gStageDisplay.main.priority[2] = 2;
    stage->corridorEnd.image.attributes = (unsigned short)((stage->corridorEnd.image.attributes & ~STAGE_SPRITE_PRIORITY_MASK) | STAGE_SPRITE_PRIORITY(1));
    MonaStage_SlideBannerIn(stage, MONA_SEQUENCE_GAME_OVER);
    PlaySoundIfEnabled(stage->play.music, MONA_MUSIC_GAME_OVER);
    i = 0;
    stage->leftTemple = 0;
    do {
        SetControlVisibility(&stage->scoreDigits[i], 0);
        i += 1;
    } while (i < MONA_SCORE_DIGITS);
    SetControlVisibility(&stage->corridorEnd, 0);
    SetControlVisibility(&stage->play.stepList, 1);
}
