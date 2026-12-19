/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MonaStage_OnRoundStart ov021_021e9270_usa_InitializeStageIndicators
#define SetControlVisibility target_0200ea20
#define _s32_div_f target_020b3f68
#define SetSpriteAnimationIndex target_0200aa2c
#define StopSoundEffect target_02005bb0
#define PlaySoundIfEnabled target_02005b84
#define MonaStage_SetScoreDigits target_021ebb28
#define gScreens target_020c94f4
#define gPlayTempo target_020c0b70
/* NAMES END */
#include "wwdiy/mona_stage.h"

extern "C" {
int _s32_div_f(int, int);
void SetControlVisibility(StageSprite *, int), SetSpriteAnimationIndex(SpriteImage *, int),
    StopSoundEffect(u8 *, int), PlaySoundIfEnabled(u8 *, int),
    MonaStage_SetScoreDigits(MonaStage *, int);
}

/* Hook onRoundStart: the light layer comes on, the torches of the lives
 * left burn in a row, the dark end of the corridor grows towards the
 * player, and the digits (hidden until the sign is near) get the new
 * score. */
extern "C" void MonaStage_OnRoundStart(MonaStage *stage) {
  int offset;
  int score;
  long i;
  int j;
  int k;

  i = 0;
  gStageDisplay.main.priority[0] = 0;
  gStageDisplay.main.priority[1] = 0;
  gStageDisplay.main.priority[2] = 1;
  stage->corridorEnd.image.attributes =
      (u16)((stage->corridorEnd.image.attributes & ~STAGE_SPRITE_PRIORITY_MASK) | STAGE_SPRITE_PRIORITY(1));
  gScreens[SCREEN_MAIN].layers |= STAGE_LAYER_BG1;
  gScreens[SCREEN_SUB].layers |= STAGE_LAYER_BG1;
  do {
    SetControlVisibility(&stage->scoreDigits[i], 0);
    i = i + 1;
  } while (i < MONA_SCORE_DIGITS);
  j = 0;
  do {
    /* torches[j] and fallingTorches[j], the first held in `i` as a
     * number: other forms get other registers. */
    offset = j * sizeof(StageSprite);
    i = (long)((u8 *)stage->torches + offset);
    STAGE_SPRITE_SPEED((StageSprite *)i) = _s32_div_f(gPlayTempo << 12, PLAY_TEMPO_BASE);
    SetControlVisibility((StageSprite *)i, 0);
    SetControlVisibility((StageSprite *)((u8 *)stage->fallingTorches + offset), 0);
    j += 1;
  } while (j < MONA_TORCHES);
  k = 0;
  while (k < stage->play.lives) {
    StageSprite *torch = &stage->torches[k];
    SetControlVisibility(torch, 1);
    stage->torches[k].x = (short)((k * 46) + 59);
    stage->torches[k].y = 121;
    SetSpriteAnimationIndex(&torch->image, MONA_SEQUENCE_TORCH);
    k += 1;
  }
  SetSpriteAnimationIndex(&stage->corridorEnd.image, MONA_SEQUENCE_DARK_GROWS);
  SetControlVisibility(&stage->corridorEnd, 1);
  stage->corridorEnd.image.attributes =
      (u16)((stage->corridorEnd.image.attributes & ~STAGE_SPRITE_PRIORITY_MASK) | STAGE_SPRITE_PRIORITY(1));
  STAGE_SPRITE_SPEED(&stage->corridorEnd) = _s32_div_f(gPlayTempo << 12, PLAY_TEMPO_BASE);
  StopSoundEffect(stage->play.music, 1);
  PlaySoundIfEnabled(stage->play.music, MONA_MUSIC_ROUND);
  score = stage->play.gamesPlayed;
  if (score > PLAY_SHOWN_SCORE_MAX) {
    score = PLAY_SHOWN_SCORE_MAX;
  }
  MonaStage_SetScoreDigits(stage, score);
}
