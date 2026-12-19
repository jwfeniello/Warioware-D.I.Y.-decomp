/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AshleyStage_OnRoundStart ov023_021e9fd0_usa_ArrangeStageTokens
#define SetControlVisibility target_0200ea20
#define gPlayTempo target_020c0b70
#define gPlayMaxLives target_021a2c44
#define SetSpriteAnimationIndex target_0200aa2c
#define SetStageSpritePosition_ov023 target_021e920c
#define StopSoundEffect target_02005bb0
#define PlaySoundIfEnabled target_02005b84
#define SetPlayMusicTempo target_021e41c4
/* NAMES END */
#include "wwdiy/ashley_stage.h"

// A round starts: shows the score and the books, one for each life left
// (the places of lost ones keep their last, empty picture), puts Red beside
// Ashley and starts the music. The sprites follow the tempo.
extern "C" void AshleyStage_OnRoundStart(AshleyStage *stage) {
  for (int i = 0; i < STAGE_SCORE_DIGITS; i++)
    SetControlVisibility(&stage->scoreDigits[i], 1);
  for (int i = 0; i < STAGE_MAX_LIVES; i++) {
    SceneSprite *book = &stage->books[i];
    SPRITE_SPEED(book) = STAGE_TEMPO_SPEED(gPlayTempo);
    SetControlVisibility(book, 0);
  }
  for (int i = 0; i < gPlayMaxLives; i++) {
    SceneSprite *book = &stage->books[i];
    SetControlVisibility(book, 1);
    if (i < stage->play.lives)
      SetSpriteAnimationIndex(book->image, ASHLEY_SUB_BOOK);
    SetStageSpritePosition_ov023(book, ASHLEY_BOOK_X(i, gPlayMaxLives), ASHLEY_BOOK_Y);
  }
  SPRITE_SPEED(&stage->red) = STAGE_TEMPO_SPEED(gPlayTempo);
  SetControlVisibility(&stage->red, 1);
  stage->red.x = ASHLEY_RED_X;
  stage->red.y = ASHLEY_RED_Y;
  SetSpriteAnimationIndex(stage->red.image, ASHLEY_MAIN_RED_GREY);
  SetControlVisibility(&stage->ashleyHead, 0);
  for (int i = 0; i < ASHLEY_STARS; i++)
    SetControlVisibility(&stage->stars[i], 0);
  StopSoundEffect(stage->play.music, 1);
  PlaySoundIfEnabled(stage->play.music, ASHLEY_MUSIC_ROUND);
  SetPlayMusicTempo(stage);
  STAGE_SET_BG_PRIORITIES();
}
