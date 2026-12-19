/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetStageSpritePosition_ov021 ov021_021e9458_usa_call
#define MonaStage_ShowScore ov021_021e9668_usa_call
#define MonaStage_OnPlay ov021_021e9848_usa_call
#define MonaStage_UpdateSpeedUp ov021_021eaa80_usa_call
#define MonaStage_UpdateBoss ov021_021eab28_usa_call
#define MonaStage_UpdateScoreScreen ov021_021eb830_usa_call
#define MonaStage_WhilePaused ov021_021ed290_usa_call
#define MonaStage_OnResume ov021_021ed294_usa_call
#define PlayStage_OnPause_ov021 ov021_021ed298_usa_call
#define QueueCanvasToVram target_01ff87cc
#define FillTilemapRange target_02008e20
#define _s32_div_f target_020b3f68
#define MonaStage_SlideBannerOut target_021ece3c
/* NAMES END */
#include "wwdiy/mona_stage.h"

extern "C" {
void QueueCanvasToVram(CanvasSurface *, int target, int offset);
void FillTilemapRange(BgLayer *, int cell);
int _s32_div_f(int, int);
void MonaStage_SlideBannerOut(MonaStage *stage);
}

#define MAIN_BG2_TARGET (GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 2)
#define SUB_BG2_TARGET (GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 2)
#define BANNER_END 240           /* ticks the speed-up and boss phases last, probably */
#define BANNER_LEAVE_FRAMES 24   /* at tempo 120 */

/* Moves a sprite. */
extern "C" void SetStageSpritePosition_ov021(volatile StageSprite *sprite, short x, short y) {
  sprite->x = x;
  sprite->y = y;
}

/* Hook showScore: Mona's stage shows the score elsewhere. */
extern "C" void MonaStage_ShowScore(void) {
}

/* Hook onPlay, when the microgame covers the stage: empties BG2 of both
 * screens. */
extern "C" void MonaStage_OnPlay(MonaStage *stage) {
  QueueCanvasToVram(&stage->blankImage, MAIN_BG2_TARGET, 0);
  QueueCanvasToVram(&stage->blankImage, SUB_BG2_TARGET, 0);
  FillTilemapRange(&gMainBg2, 0);
  FillTilemapRange(&gSubBg2, 0);
}

/* Hooks updateSpeedUp and updateBoss: shortly before the phase ends, sends
 * the "Speed Up" or "Boss Stage" banner away once. */
extern "C" void MonaStage_UpdateSpeedUp(MonaStage *stage, int time) {
  int ticks = time >> 12;
  if (stage->bannerLeaving == 0) {
    if (ticks >= BANNER_END - _s32_div_f(BANNER_LEAVE_FRAMES * 120, gPlayTempo))
      MonaStage_SlideBannerOut(stage);
  }
}

extern "C" void MonaStage_UpdateBoss(MonaStage *stage, int time) {
  int ticks = time >> 12;
  if (stage->bannerLeaving == 0) {
    if (ticks >= BANNER_END - _s32_div_f(BANNER_LEAVE_FRAMES * 120, gPlayTempo))
      MonaStage_SlideBannerOut(stage);
  }
}

/* Hooks this stage has nothing to do for. */
extern "C" void MonaStage_UpdateScoreScreen(void) {
}

extern "C" void MonaStage_WhilePaused(void) {
}

extern "C" void MonaStage_OnResume(void) {
}

/* The empty onPause of the play scene itself, in this overlay's copy of the
 * scene's vtable; the stage has its own. */
extern "C" void PlayStage_OnPause_ov021(void) {
}
