/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartPlayLevelUp ov020_021e3fbc_usa_ResetNextScenePosition
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "wwdiy/microgame_play.h"
extern "C" void SetControlVisibility(void *, int);

/* Starts the level-up screen after a boss game (FinishTimedSceneRound, in
 * sessions where IsSpecialRoundMode holds): time 0, one more level,
 * gamesInLevel back to 0, step PLAY_STEP_LEVEL_UP, the pause button
 * hidden, then onLevelUp. */
extern "C" void StartPlayLevelUp(MicrogamePlayScene *scene) {
  MicrogamePlay *play = PLAY(scene);
  play->time = 0;
  play->previousTime = 0;
  ++play->level;
  play->gamesInLevel = 0;
  PLAY_SET_CALLBACK(play->stepList.step, PLAY_STEP_LEVEL_UP);
  SetControlVisibility(&play->pauseButton, 0);
  scene->onLevelUp();
}
