/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AshleyStage_UpdateSpeedUp ov023_021eb4c0_usa_call
#define ShowAshleySceneryStep target_021ed7c4
#define ShowAshleyFigureStep target_021ed69c
#define SetSpriteAnimationIfChanged target_0200aa6c
/* NAMES END */
#include "wwdiy/ashley_stage.h"

#define SCENERY_LOOP 60       /* ticks of one round of the scenery's steps */
#define RED_PEEKS_AT 18       /* ticks into the speed-up phase */

/* Hook updateSpeedUp: the scenery runs in a loop behind Ashley, and Red
 * peeks in once the phase has begun. */
extern "C" void AshleyStage_UpdateSpeedUp(AshleyStage *stage, int time) {
  int ticks = time >> 12;
  int step;
  for (step = time >> 12; step > SCENERY_LOOP; step -= SCENERY_LOOP)
    ;
  ShowAshleySceneryStep(stage, step, gAshleyLoopScenery, 6);
  for (step = ticks; step > SCENERY_LOOP + 4; step -= SCENERY_LOOP)
    ;
  ShowAshleyFigureStep(stage, step, gAshleyIdleFigure, 13);
  if (ticks > RED_PEEKS_AT) {
    stage->red.x = ASHLEY_RED_PEEK_X;
    stage->red.y = ASHLEY_RED_PEEK_Y;
    SetSpriteAnimationIfChanged(stage->red.image, ASHLEY_MAIN_RED_PEEK);
  }
}
