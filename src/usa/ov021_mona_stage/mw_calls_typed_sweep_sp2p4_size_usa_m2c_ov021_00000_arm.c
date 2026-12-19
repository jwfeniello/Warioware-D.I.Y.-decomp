/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MonaStage_OnWon ov021_021e9a68_usa_m2c_sweep_sp2p4_natural_s
#define SetControlVisibility target_0200ea20
#define PlaySoundEffect target_02005ba4
#define SetSpriteAnimationIndex target_0200aa2c
#define SetTrackTempoAndPitch target_021e42ec
#define _s32_div_f target_020b3f68
#define gPlayMaxLives target_021a2c44
#define gPlayTempo target_020c0b70
/* NAMES END */
#include "wwdiy/mona_stage.h"

void PlaySoundEffect();
void SetSpriteAnimationIndex();
void SetControlVisibility();
void SetTrackTempoAndPitch();
int _s32_div_f();

/* Hook onWon: the dark end of the corridor shrinks away, with the score
 * and the torches of the lives on the top screen. (updateWonOutro lights
 * up the tiki faces.) */
void MonaStage_OnWon(MonaStage *stage) {
    int visible;
    int i;
    int j;

    j = 0;
    do {
        SetControlVisibility(&stage->scoreDigits[j], 1);
        j += 1;
    } while (j < MONA_SCORE_DIGITS);
    i = 0;
    do {
        if (i < gPlayMaxLives) {
            visible = 1;
        } else {
            visible = 0;
        }
        SetControlVisibility(&stage->torches[i], visible);
        i += 1;
    } while (i < MONA_TORCHES);
    SetSpriteAnimationIndex(&stage->corridorEnd.image, MONA_SEQUENCE_DARK_SHRINKS);
    SetControlVisibility(&stage->corridorEnd, 1);
    stage->corridorEnd.image.attributes = (unsigned short)(stage->corridorEnd.image.attributes & ~STAGE_SPRITE_PRIORITY_MASK);
    STAGE_SPRITE_SPEED(&stage->corridorEnd) = _s32_div_f(gPlayTempo << 12, PLAY_TEMPO_BASE);
    PlaySoundEffect(stage->sound, MONA_SOUND_WON);
    SetTrackTempoAndPitch(stage, stage->sound);
}
