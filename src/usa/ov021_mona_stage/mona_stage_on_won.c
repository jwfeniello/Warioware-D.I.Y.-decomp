#include "wwdiy/mona_stage.h"

void PlaySoundEffect();
void SetSpriteAnimationIndex();
void SetControlVisibility();
void SetSoundPlayTempo();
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
    SetSoundPlayTempo(stage, stage->sound);
}
