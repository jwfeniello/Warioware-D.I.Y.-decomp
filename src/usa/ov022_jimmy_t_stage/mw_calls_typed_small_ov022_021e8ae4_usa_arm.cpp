/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetStageSpritePosition_ov022 ov022_021e8ae4_usa_call
#define JimmyTStage_ShowScore ov022_021e9bd8_usa_call
#define JimmyTStage_OnPlay ov022_021e9c8c_usa_call
#define JimmyTStage_OnTimeUp ov022_021e9d40_usa_call
#define JimmyTStage_OnResult ov022_021e9d44_usa_call
#define JimmyTStage_OnGameOver ov022_021eacf4_usa_call
#define JimmyTStage_OnScoreScreen ov022_021eada4_usa_call
#define JimmyTStage_WhilePaused ov022_021eb4cc_usa_call
#define JimmyTStage_OnResume ov022_021eb4d0_usa_call
#define JimmyTStage_OnPause ov022_021eb4d4_usa_call
#define QueueCanvasToVram target_01ff87cc
#define FillTilemapRange target_02008e20
#define SetControlVisibility target_0200ea20
#define PlaySoundIfEnabled target_02005b84
#define JimmyTStage_SlideBanner target_021eb36c
/* NAMES END */
#include "wwdiy/jimmy_t_stage.h"

extern "C" {
void QueueCanvasToVram(CanvasSurface *, int target, int offset);
void FillTilemapRange(BgLayer *, int cell);
void SetControlVisibility(void *, int);
void PlaySoundIfEnabled(unsigned char *music, int id);
void JimmyTStage_SlideBanner(JimmyTStage *stage, int sequence);
}

#define MAIN_BG2_TARGET (GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 2)
#define JIMMY_MUSIC_GAME_OVER 0x1BA

/* Moves a sprite. */
extern "C" void SetStageSpritePosition_ov022(volatile StageSprite *sprite, short x, short y) {
  sprite->x = x;
  sprite->y = y;
}

/* Hook showScore; this stage shows the score elsewhere. */
extern "C" void JimmyTStage_ShowScore(void) {
}

/* Hook onPlay, when the microgame covers the stage: empties main BG2. */
extern "C" void JimmyTStage_OnPlay(JimmyTStage *stage) {
  QueueCanvasToVram(&stage->blankImage, MAIN_BG2_TARGET, 0);
  FillTilemapRange(&gMainBg2, 0);
}

/* Hooks this stage has nothing to do for. */
extern "C" void JimmyTStage_OnTimeUp(void) {
}

extern "C" void JimmyTStage_OnResult(void) {
}

/* Hook onGameOver: the "Game Over" banner and its music. */
extern "C" void JimmyTStage_OnGameOver(JimmyTStage *stage) {
  SetControlVisibility(&stage->play.stepList, 1);
  JimmyTStage_SlideBanner(stage, JIMMY_SEQUENCE_GAME_OVER);
  PlaySoundIfEnabled(stage->play.music, JIMMY_MUSIC_GAME_OVER);
}

/* More hooks this stage has nothing to do for. */
extern "C" void JimmyTStage_OnScoreScreen(void) {
}

extern "C" void JimmyTStage_WhilePaused(void) {
}

extern "C" void JimmyTStage_OnResume(void) {
}

extern "C" void JimmyTStage_OnPause(void) {
}
