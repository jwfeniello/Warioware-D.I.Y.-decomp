/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetStageSpritePosition_ov023 ov023_021e920c_usa_call
#define AshleyStage_UpdateRoundStart ov023_021ea1d4_usa_call
#define AshleyStage_OnScoreScreen ov023_021ecbd0_usa_call
#define AshleyStage_UpdateScoreScreen ov023_021ecc04_usa_call
#define AshleyStage_WhilePaused ov023_021edfc8_usa_call
#define AshleyStage_OnResume ov023_021edfcc_usa_call
#define PlayStage_OnPause_ov023 ov023_021edfd0_usa_call
#define ShowAshleySceneryStep target_021ed7c4
#define ShowAshleyFigureStep target_021ed69c
#define SetControlVisibility target_0200ea20
#define PlaySoundIfEnabled target_02005b84
/* NAMES END */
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
