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
