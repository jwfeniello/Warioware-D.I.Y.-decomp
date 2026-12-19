/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JimmyTStage_OnRoundStart ov022_021e99a4_usa_ResetSceneSprites
#define SetControlVisibility target_0200ea20
#define SetPlayMusicTempo target_021e41c4
#define gPlayTempo target_020c0b70
#define gPlayMaxLives target_021a2c44
/* NAMES END */
#include "wwdiy/jimmy_t_stage.h"

extern "C" {
void SetControlVisibility(StageSprite *, int), SetPlayMusicTempo(JimmyTStage *);
}

/* Hook onRoundStart: shows the score and the life notes, hides the
 * sparkles, the afro and the banner of the last round, sets the tempo of
 * the notes' animation and of the music, and changes the side Jimmy leans
 * to. The notes of lost lives are shown too, but their animation ended on
 * an empty picture. */
extern "C" void JimmyTStage_OnRoundStart(JimmyTStage *stage) {
  for (int i = 0; i < JIMMY_SCORE_DIGITS; i++)
    SetControlVisibility(&stage->scoreDigits[i], 1);
  for (int i = 0; i < JIMMY_NOTES; i++) {
    StageSprite *note = &stage->lifeNotes[i];
    STAGE_SPRITE_SPEED(note) = PLAY_TICKS_PER_FRAME(gPlayTempo);
    SetControlVisibility(note, 0);
  }
  for (int i = 0; i < gPlayMaxLives; i++)
    SetControlVisibility(&stage->lifeNotes[i], 1);
  for (int i = 0; i < JIMMY_SPARKLES; i++)
    SetControlVisibility(&stage->sparkles[i], 0);
  SetControlVisibility(&stage->hair, 0);
  SetControlVisibility(&stage->banner, 0);
  SetPlayMusicTempo(stage);
  if (stage->leanLeft)
    stage->leanLeft = 0;
  else
    stage->leanLeft = 1;
}
