/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepPlayScoreScreenIdle ov020_021e2f4c_usa_AdvanceLoopingScenePosition
#define UpdatePlayPaletteCycle target_021e45ac
/* NAMES END */
#include "wwdiy/microgame_play.h"
extern "C" void UpdatePlayPaletteCycle(MicrogamePlay *, int);

/* Step PLAY_STEP_SCORE_SCREEN_IDLE: the score screen once it has opened.
 * The time runs at one tick per frame and wraps every
 * PLAY_SCORE_LOOP_TICKS; runs updateScoreScreen and the palette cycle.
 * Probably left through the score panel's buttons (PLAY_STEP_RETRY_BUTTON). */
extern "C" void StepPlayScoreScreenIdle(MicrogamePlayScene *scene) {
  MicrogamePlay *play = PLAY(scene);
  play->time += PLAY_TICK;
  if (play->time > PLAY_SCORE_LOOP_TICKS * PLAY_TICK)
    play->time -= PLAY_SCORE_LOOP_TICKS * PLAY_TICK;
  scene->updateScoreScreen(play->time);
  int offset = PLAY_VIRTUAL_BASE_OFFSET(play);
  UpdatePlayPaletteCycle(play, *(int *)((unsigned char *)play + offset + PLAY_VIRTUAL_BASE_TIME));
}
