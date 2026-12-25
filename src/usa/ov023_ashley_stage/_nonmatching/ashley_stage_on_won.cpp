#include "wwdiy/ashley_stage.h"
#pragma always_inline on

/* The star tables again, as const: the compiler then loads y before the
 * first store. */
extern "C" extern const int gAshleyStarXs[ASHLEY_STARS], gAshleyStarYs[ASHLEY_STARS],
    gAshleyStarSpeeds[ASHLEY_STARS];

/* stage->starMotion[i] is STAR_ROW(stage, i)->starMotion[0]: the compiler
 * makes other code of the plain expression. */
#define STAR_ROW(stage, i) \
  ((AshleyStage *)((unsigned char *)(stage) + (i) * sizeof(AshleyStarMotion)))

static inline void PlaceSprite(SceneSprite *sprite, int x, int y) {
  sprite->x = x;
  sprite->y = y;
}

/* A won game: the books open and close, and three shooting stars wait to
 * the right of the top screen; AshleyStage_UpdateWonOutro lets them fly.
 * Starts the scene in colour. */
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
    int x = gAshleyStarXs[i] + ASHLEY_STAR_START_X;
    int y = gAshleyStarYs[i];
    AshleyStage *row = STAR_ROW(stage, i);
    row->starMotion[0].x = x << 12;
    row->starMotion[0].y = y << 12;
    int speed = gAshleyStarSpeeds[i];
    stage->starMotion[i].speedX = _s32_div_f((speed * gPlayTempo) << 12, PLAY_TEMPO_BASE);
    stage->starMotion[i].speedY = -stage->starMotion[i].speedX / 4;
  }
  for (int i = 0; i < ASHLEY_STARS; ++i) {
    PlaceSprite(&stage->stars[i], stage->starMotion[i].x >> 12, stage->starMotion[i].y >> 12);
    SetControlVisibility(&stage->stars[i], 1);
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
