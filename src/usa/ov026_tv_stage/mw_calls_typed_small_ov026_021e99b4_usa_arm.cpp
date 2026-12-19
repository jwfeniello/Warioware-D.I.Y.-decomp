/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TvStage_OnPlay ov026_021e99b4_usa_call
#define TvStage_OnResult ov026_021e9af8_usa_call
#define SetStageSpritePosition_ov026 ov026_021eb9c4_usa_call
#define SetTvSpriteTempo ov026_021ec7dc_usa_call
#define TvStage_OnResume ov026_021ec848_usa_call
#define TvStage_OnPause ov026_021ec84c_usa_call
#define PlayStage_WhilePaused_ov026 ov026_021ec850_usa_call
#define QueueCanvasToVram target_01ff87cc
#define FillTilemapRange target_02008e20
#define _s32_div_f target_020b3f68
/* NAMES END */
#include "wwdiy/tv_stage.h"

extern "C" {
void QueueCanvasToVram(CanvasSurface *, int target, int offset);
void FillTilemapRange(BgLayer *, int cell);
int _s32_div_f(int, int);
}

#define MAIN_BG2_TARGET (GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 2)
#define SUB_BG2_TARGET (GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 2)
/* The playing speed of the image's cell animation, 20.12 (a field of the
 * NitroSystem animation at SpriteImage + 0x20). */
#define IMAGE_SPEED(image) (*(int *)((image)->pad30 + 4))

/* Hook onPlay, when the microgame covers the stage: empties BG2 of both
 * screens. */
extern "C" void TvStage_OnPlay(TvStage *stage) {
  QueueCanvasToVram(&stage->blankTile, MAIN_BG2_TARGET, 0);
  QueueCanvasToVram(&stage->blankTile, SUB_BG2_TARGET, 0);
  FillTilemapRange(&gMainBg2, 0);
  FillTilemapRange(&gSubBg2, 0);
}

/* Hook onResult; this stage has nothing to do for it. */
extern "C" void TvStage_OnResult(void) {
}

/* Moves a sprite. */
extern "C" void SetStageSpritePosition_ov026(volatile StageSprite *sprite, short x, short y) {
  sprite->x = x;
  sprite->y = y;
}

/* Makes a sprite's animation follow the session's tempo. */
extern "C" void SetTvSpriteTempo(TvStage *, SpriteImage *image) {
  IMAGE_SPEED(image) = _s32_div_f(gPlayTempo << 12, PLAY_TEMPO_BASE);
}

/* Hooks this stage has nothing to do for. */
extern "C" void TvStage_OnResume(void) {
}

extern "C" void TvStage_OnPause(void) {
}

/* The empty whilePaused of the play scene itself, in this overlay's copy of the
 * scene's vtable; the stage has its own. */
extern "C" void PlayStage_WhilePaused_ov026(void) {
}
