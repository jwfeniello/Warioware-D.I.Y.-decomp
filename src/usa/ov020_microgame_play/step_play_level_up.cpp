#include "wwdiy/microgame_play.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/ov020_microgame_play.h"
extern "C" {
void SetPlayMusicTempo(MicrogamePlay *);
}

/* Step PLAY_STEP_LEVEL_UP: the level-up screen. Runs updateLevelUp for
 * PLAY_LEVEL_UP_TICKS at one tick per frame (not scaled by the tempo), then
 * shows the speed-up screen if the round list asks for it, or starts the
 * next round. */
extern "C" void StepPlayLevelUp(MicrogamePlayScene *scene) {
  MicrogamePlay *play = PLAY(scene);
  if (play->paused) {
    scene->whilePaused();
    return;
  }
  play->time += PLAY_TICK;
  scene->updateLevelUp(play->time);
  if (play->time < PLAY_LEVEL_UP_TICKS * PLAY_TICK)
    return;
  if (play->rounds.speedUp) {
    play->time = 0;
    play->previousTime = 0;
    SetControlVisibility(&play->pauseButton, 1);
    scene->onSpeedUp();
    SetPlayMusicTempo(play);
    PLAY_SET_CALLBACK(play->stepList.step, PLAY_STEP_SPEED_UP_AFTER_LEVEL);
  } else {
    SetControlVisibility(&play->pauseButton, 1);
    StartPlayRound(play);
  }
}
