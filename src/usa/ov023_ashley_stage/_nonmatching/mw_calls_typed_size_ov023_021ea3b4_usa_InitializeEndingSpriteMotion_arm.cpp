/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AshleyStage_OnWon ov023_021ea3b4_usa_InitializeEndingSpriteMotion
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define gPlayMaxLives target_021a2c44
#define _s32_div_f target_020b3f68
#define gPlayTempo target_020c0b70
#define ShowAshleySceneryStep target_021ed7c4
#define ShowAshleyFigureStep target_021ed69c
/* NAMES END */
#include "wwdiy/ashley_stage.h"

// stage->starMotion[i] is STAR_ROW(stage, i)->starMotion[0]: the compiler
// makes other code of the plain expression.
#define STAR_ROW(stage, i) \
  ((AshleyStage *)((unsigned char *)(stage) + (i) * sizeof(AshleyStarMotion)))

// A won game: the books open and close, and three shooting stars wait to
// the right of the top screen; AshleyStage_UpdateWonOutro lets them fly.
// Starts the scene in colour.
extern "C" void AshleyStage_OnWon(AshleyStage *stage) {
  for (int i = 0; i < STAGE_SCORE_DIGITS; ++i)
    SetControlVisibility(&stage->scoreDigits[i], 1);
  for (int i = 0; i < STAGE_MAX_LIVES; ++i) {
    SceneSprite *book = &stage->books[i];
    SetControlVisibility(book, i < gPlayMaxLives);
    if (i < stage->play.lives)
      SetSpriteAnimationIndex(book->image, ASHLEY_SUB_BOOK_FLAPS);
  }
  for (int i = 0; i < ASHLEY_STARS; ++i) {
    int x = gAshleyStarX[i] + ASHLEY_STAR_START_X, y = gAshleyStarY[i];
    AshleyStage *row = STAR_ROW(stage, i);
    row->starMotion[0].x = x << 12;
    row->starMotion[0].y = y << 12;
    int speed = _s32_div_f((gAshleyStarSpeed[i] * gPlayTempo) << 12, PLAY_TEMPO_BASE);
    row->starMotion[0].speedX = speed;
    row->starMotion[0].speedY = -speed / 4;
  }
  for (int i = 0; i < ASHLEY_STARS; ++i) {
    SceneSprite *star = &stage->stars[i];
    int x = stage->starMotion[i].x, y = stage->starMotion[i].y;
    star->x = x >> 12;
    star->y = y >> 12;
    SetControlVisibility(star, 1);
  }
  stage->red.x = ASHLEY_RED_X;
  stage->red.y = ASHLEY_RED_Y;
  SetSpriteAnimationIndex(stage->red.image, ASHLEY_MAIN_RED_GREY);
  SetControlVisibility(&stage->red, 1);
  ShowAshleySceneryStep(stage, 0, gAshleyWonScenery, ASHLEY_WON_SCENERY_STEPS);
  ShowAshleyFigureStep(stage, 0, gAshleyWonFigure, ASHLEY_WON_FIGURE_STEPS);
  STAGE_SET_BG_PRIORITIES();
  stage->soundPlayed = 0;
}
