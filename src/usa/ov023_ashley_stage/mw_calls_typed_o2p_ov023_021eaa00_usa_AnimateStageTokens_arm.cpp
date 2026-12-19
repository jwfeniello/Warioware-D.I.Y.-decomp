/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AshleyStage_UpdateWonOutro ov023_021eaa00_usa_AnimateStageTokens
#define ShowAshleySceneryStep target_021ed7c4
#define ShowAshleyFigureStep target_021ed69c
#define PlaySoundEffect target_02005ba4
#define SetSoundPlayTempo target_021e42ec
#define SetSpriteAnimationIfChanged target_0200aa6c
/* NAMES END */
#include "wwdiy/ashley_stage.h"

// stage->starMotion[i] is STAR_ROW(stage, i)->starMotion[0]: the compiler
// makes other code of the plain expression.
#define STAR_ROW(stage, i) \
  ((AshleyStage *)((unsigned char *)(stage) + (i) * sizeof(AshleyStarMotion)))

/* Moves a sprite. */
static inline void PlaceSprite(SceneSprite *sprite, short x, short y) {
  sprite->x = x;
  sprite->y = y;
}

// Every frame after a won game: the scene in colour, after tick 30 the
// shooting stars with their sound, and after tick 34 Red dances.
extern "C" void AshleyStage_UpdateWonOutro(AshleyStage *stage, int time) {
  int ticks = STAGE_TICKS(time);
  ShowAshleySceneryStep(stage, ticks, gAshleyWonScenery, ASHLEY_WON_SCENERY_STEPS);
  ShowAshleyFigureStep(stage, ticks, gAshleyWonFigure, ASHLEY_WON_FIGURE_STEPS);
  if (ticks > 30) {
    int i = 0;
    do {
      AshleyStage *row = STAR_ROW(stage, i);
      row->starMotion[0].x += row->starMotion[0].speedX;
      row->starMotion[0].y += row->starMotion[0].speedY;
      PlaceSprite(&stage->stars[i], row->starMotion[0].x >> 12, row->starMotion[0].y >> 12);
      ++i;
    } while (i < ASHLEY_STARS);
    if (!stage->soundPlayed) {
      PlaySoundEffect(stage->sound, ASHLEY_SOUND_STARS);
      SetSoundPlayTempo(stage, stage->sound);
      stage->soundPlayed = 1;
    }
  }
  if (ticks > 34) {
    stage->red.x = ASHLEY_RED_X;
    stage->red.y = ASHLEY_RED_Y;
    SetSpriteAnimationIfChanged(stage->red.image, ASHLEY_MAIN_RED_DANCE);
  }
}
