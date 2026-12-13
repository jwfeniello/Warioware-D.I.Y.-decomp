/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepPlaySpeedUp ov020_021e24c8_usa_scene_step
#define StartPlayRound target_021e3cc0
/* NAMES END */
#include "wwdiy/microgame_play.h"
extern "C" void StartPlayRound(void *);

/* Step PLAY_STEP_SPEED_UP: the speed-up screen. Runs updateSpeedUp with the
 * scene time for PLAY_SPEED_UP_TICKS, then starts the next round. */
extern "C" void StepPlaySpeedUp(MicrogamePlayScene *scene) {
  MicrogamePlay *play = PLAY(scene);
  if (play->paused) {
    scene->whilePaused();
    return;
  }
  play->time += PLAY_TICKS_PER_FRAME(gPlayTempo);
  scene->updateSpeedUp(play->time);
  if (play->time >= PLAY_SPEED_UP_TICKS * PLAY_TICK)
    StartPlayRound(scene);
}
