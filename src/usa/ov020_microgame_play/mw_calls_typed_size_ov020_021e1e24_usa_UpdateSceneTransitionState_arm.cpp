/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepPlayResult ov020_021e1e24_usa_UpdateSceneTransitionState
#define CopyTilemapCellRange target_02008fc8
#define QueueCanvasToVram target_01ff87cc
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "wwdiy/microgame_play.h"
extern "C" {
void QueueCanvasToVram(CanvasSurface *, int, int), SetControlVisibility(void *, int),
    CopyTilemapCellRange(BgLayer *, int, void *, int, int);
}

/* Step PLAY_STEP_RESULT: waits until PLAY_RESULT_START_TICKS after the
 * microgame's start plus its length, runs updateResult for
 * PLAY_RESULT_TICKS, then puts the screens back (layer values, the BG
 * canvas and tiles), stops the command text's callback and moves on to
 * PLAY_STEP_OUTRO. A lost game costs a life (if any are left); then it
 * calls onWonLife when a won boss game (or flag6) can give a life back
 * outside PLAY_MODE_SETS_TO_BOSS, else onWon or onLost. */
extern "C" void StepPlayResult(MicrogamePlayScene *scene) {
  MicrogamePlay *play = PLAY(scene);
  if (play->paused) {
    scene->whilePaused();
    return;
  }
  play->time += PLAY_TICKS_PER_FRAME(gPlayTempo);
  int time = play->time - ((play->playLength + PLAY_RESULT_START_TICKS) << 12);
  if (time < 0)
    return;
  if (time < PLAY_RESULT_TICKS * PLAY_TICK) {
    scene->updateResult(time);
    return;
  }
  gScreens[SCREEN_MAIN].unknown64 = 0;
  gScreens[SCREEN_SUB].unknown64 = 0;
  QueueCanvasToVram(&play->surfaces[2], GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE | GRAPHICS_BG, 0);
  CopyTilemapCellRange(gBgLayers, 0, play->bgResources[2], 0x780, 0x600);
  CopyTilemapCellRange(&gSubBg0, 0, play->bgResources[2], 0x180, 0x600);
  play->commandText.step = gNoCallback;
  SetControlVisibility(&play->widget27DC, 0);
  PLAY_SET_CALLBACK(play->stepList.step, PLAY_STEP_OUTRO);
  if (!play->runtime.won && play->lives >= 1)
    --play->lives;
  if (play->runtime.won) {
    if ((play->rounds.boss || play->rounds.flag6) && play->lives < gPlayMaxLives &&
        gPlayMode != PLAY_MODE_SETS_TO_BOSS)
      scene->onWonLife();
    else
      scene->onWon();
  } else
    scene->onLost();
}
