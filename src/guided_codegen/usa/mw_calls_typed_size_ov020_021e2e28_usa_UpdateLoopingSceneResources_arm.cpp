/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepPlayScoreScreen ov020_021e2e28_usa_UpdateLoopingSceneResources
#define ScalePaletteColors target_02007d10
#define UpdatePlayPaletteCycle target_021e45ac
/* NAMES END */
#include "wwdiy/microgame_play.h"
extern "C" {
void UpdatePlayPaletteCycle(MicrogamePlay *, int),
    ScalePaletteColors(PaletteBuffer *, int, int, int, int);
}

/* Step PLAY_STEP_SCORE_SCREEN: the score screen as it opens. The time runs
 * at one tick per frame and wraps every PLAY_SCORE_LOOP_TICKS; after
 * PLAY_SCORE_SETTLE_TICKS the step becomes PLAY_STEP_SCORE_SCREEN_IDLE.
 * Scales the four palettes (ScalePaletteColors(palette, 0, 144, 0, 30)),
 * runs updateScoreScreen and the palette cycle. */
extern "C" void StepPlayScoreScreen(MicrogamePlayScene *scene) {
  MicrogamePlay *play = PLAY(scene);
  play->time += PLAY_TICK;
  if (play->time > PLAY_SCORE_LOOP_TICKS * PLAY_TICK)
    play->time -= PLAY_SCORE_LOOP_TICKS * PLAY_TICK;
  if (play->time >= PLAY_SCORE_SETTLE_TICKS * PLAY_TICK) {
    PLAY_SET_CALLBACK(play->stepList.step, PLAY_STEP_SCORE_SCREEN_IDLE);
  }
  ScalePaletteColors(gPalettes, 0, 144, 0, 30);
  ScalePaletteColors(&gSubBgPalette, 0, 144, 0, 30);
  ScalePaletteColors(&gMainObjPalette, 0, 144, 0, 30);
  ScalePaletteColors(&gSubObjPalette, 0, 144, 0, 30);
  scene->updateScoreScreen(play->time);
  int offset = PLAY_VIRTUAL_BASE_OFFSET(play);
  UpdatePlayPaletteCycle(play, *(int *)((unsigned char *)play + offset + PLAY_VIRTUAL_BASE_TIME));
}
