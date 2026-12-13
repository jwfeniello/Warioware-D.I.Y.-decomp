/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepPlayTimeUp ov020_021e1d5c_usa_UpdateOffsetScenePosition
#define UpdateMicrogameInputAndSimulation target_01ffae8c
/* NAMES END */
#include "wwdiy/microgame_play.h"
extern "C" void UpdateMicrogameInputAndSimulation(MicrogameRuntime *);

/* Step PLAY_STEP_TIME_UP: the PLAY_TIME_UP_TICKS after the microgame's time
 * ran out, during which it keeps running. Runs updateTimeUp with the time
 * since then, then moves on to PLAY_STEP_RESULT and calls onResult. */
extern "C" void StepPlayTimeUp(MicrogamePlayScene *scene) {
  MicrogamePlay *play = PLAY(scene);
  if (play->paused) {
    scene->whilePaused();
    return;
  }
  play->time += PLAY_TICKS_PER_FRAME(gPlayTempo);
  int time = play->time - ((play->playLength + PLAY_INTRO_TICKS) << 12);
  if (time >= PLAY_TIME_UP_TICKS * PLAY_TICK) {
    PLAY_SET_CALLBACK(play->stepList.step, PLAY_STEP_RESULT);
    scene->onResult();
  } else {
    scene->updateTimeUp(time);
  }
  UpdateMicrogameInputAndSimulation(&play->runtime);
}
