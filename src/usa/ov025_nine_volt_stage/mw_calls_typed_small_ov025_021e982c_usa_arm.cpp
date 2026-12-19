/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetStageSpritePosition_ov025 ov025_021e982c_usa_call
#define NineVoltStage_ShowScore ov025_021ead8c_usa_call
#define NineVoltStage_OnPlay ov025_021eb0e8_usa_call
#define NineVoltStage_UpdateGameOver ov025_021ee6dc_usa_call
#define NineVoltStage_WhilePaused ov025_021efcb8_usa_call
#define NineVoltStage_OnResume ov025_021efcbc_usa_call
#define PlayStage_OnPause_ov025 ov025_021efcc0_usa_call
#define QueueCanvasToVram target_01ff87cc
#define FillTilemapRange target_02008e20
#define SetControlVisibility target_0200ea20
#define UpdateSpriteImageMatrix target_0200a90c
/* NAMES END */
#include "wwdiy/nine_volt_stage.h"

extern "C" {
void QueueCanvasToVram(CanvasSurface *, int target, int offset);
void FillTilemapRange(BgLayer *, int cell);
void SetControlVisibility(StageSprite *sprite, int visible);
void UpdateSpriteImageMatrix(SpriteImage *image);
}

#define MAIN_BG2_TARGET (GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 2)
#define SUB_BG2_TARGET (GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 2)
#define MESSAGE_AT 21            /* ticks into the game over phase */

/* Moves a sprite. */
extern "C" void SetStageSpritePosition_ov025(volatile StageSprite *sprite, short x, short y) {
  sprite->x = x;
  sprite->y = y;
}

/* Hook showScore; this stage shows the score elsewhere. */
extern "C" void NineVoltStage_ShowScore(void) {
}

/* Hook onPlay, when the microgame covers the stage: empties BG2 of both
 * screens. */
extern "C" void NineVoltStage_OnPlay(NineVoltStage *stage) {
  QueueCanvasToVram(&stage->blankTile, MAIN_BG2_TARGET, 0);
  QueueCanvasToVram(&stage->blankTile, SUB_BG2_TARGET, 0);
  FillTilemapRange(&gMainBg2, 0);
  FillTilemapRange(&gSubBg2, 0);
}

/* Hook updateGameOver: shows the message after a moment. Its matrix is
 * rebuilt every frame, probably because its motion changes its size or
 * angle. */
extern "C" void NineVoltStage_UpdateGameOver(NineVoltStage *stage, int time) {
  if (time >> 12 >= MESSAGE_AT)
    SetControlVisibility(&stage->message, 1);
  UpdateSpriteImageMatrix(stage->message.image);
}

/* Hooks this stage has nothing to do for. */
extern "C" void NineVoltStage_WhilePaused(void) {
}

extern "C" void NineVoltStage_OnResume(void) {
}

/* The empty onPause of the play scene itself, in this overlay's copy of the
 * scene's vtable; the stage has its own. */
extern "C" void PlayStage_OnPause_ov025(void) {
}
