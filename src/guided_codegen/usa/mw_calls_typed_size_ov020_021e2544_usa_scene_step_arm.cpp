/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepPlayBossIntro ov020_021e2544_usa_scene_step
#define StartPlayRound target_021e3cc0
/* NAMES END */
#include "wwdiy/microgame_play.h"
extern "C" void StartPlayRound(void *);

/* Step PLAY_STEP_BOSS_INTRO: the screen before the boss game. Runs
 * updateBoss with the scene time for PLAY_BOSS_TICKS, then starts the
 * round. */
extern "C" void StepPlayBossIntro(MicrogamePlayScene *scene) {
  MicrogamePlay *play = PLAY(scene);
  if (play->paused) {
    scene->whilePaused();
    return;
  }
  play->time += PLAY_TICKS_PER_FRAME(gPlayTempo);
  scene->updateBoss(play->time);
  if (play->time >= PLAY_BOSS_TICKS * PLAY_TICK)
    StartPlayRound(scene);
}
