/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepPlayCommand ov020_021e19b4_usa_UpdateTimedScenePosition
#define UpdateMicrogameInputAndSimulation target_01ffae8c
/* NAMES END */
#include "wwdiy/microgame_play.h"
extern "C" void UpdateMicrogameInputAndSimulation(MicrogameRuntime *);

/* Step PLAY_STEP_COMMAND: the first PLAY_COMMAND_TICKS of the microgame,
 * while the command is shown. Runs updateCommand with the time since the
 * microgame started, then moves on to PLAY_STEP_PLAY and calls onPlay. The
 * microgame itself runs every frame. */
extern "C" void StepPlayCommand(MicrogamePlayScene *scene) {
  MicrogamePlay *play = PLAY(scene);
  if (play->paused) {
    scene->whilePaused();
    return;
  }
  int time = (play->time += PLAY_TICKS_PER_FRAME(gPlayTempo)) - PLAY_INTRO_TICKS * PLAY_TICK;
  if (time < PLAY_COMMAND_TICKS * PLAY_TICK) {
    scene->updateCommand(time);
  } else {
    PLAY_SET_CALLBACK(play->stepList.step, PLAY_STEP_PLAY);
    scene->onPlay();
  }
  UpdateMicrogameInputAndSimulation(&play->runtime);
}
