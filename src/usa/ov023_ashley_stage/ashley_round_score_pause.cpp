#include "wwdiy/ashley_stage.h"

/* Moves a sprite. */
extern "C" void SetStageSpritePosition_ov023(volatile SceneSprite *sprite, short x, short y) {
  sprite->x = x;
  sprite->y = y;
}

/* Hook updateRoundStart: Ashley and the scenery at rest between two
 * microgames. */
extern "C" void AshleyStage_UpdateRoundStart(AshleyStage *stage, int time) {
  int ticks = time >> 12;
  ShowAshleySceneryStep(stage, ticks, gAshleyIdleScenery, 12);
  ShowAshleyFigureStep(stage, ticks, gAshleyIdleFigure, 13);
}

/* Hook onScoreScreen: takes the caption away and starts the score
 * music. */
extern "C" void AshleyStage_OnScoreScreen(AshleyStage *stage) {
  SetControlVisibility(&stage->caption, 0);
  PlaySoundIfEnabled(stage->play.music, ASHLEY_MUSIC_SCORE);
}

/* Hooks this stage has nothing to do for. */
extern "C" void AshleyStage_UpdateScoreScreen(void) {
}

extern "C" void AshleyStage_WhilePaused(void) {
}

extern "C" void AshleyStage_OnResume(void) {
}

/* The empty onPause of the play scene itself, in this overlay's copy of the
 * scene's vtable; the stage has its own. */
extern "C" void PlayStage_OnPause_ov023(void) {
}
