/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructPlayLabel ov020_021de8a0_usa_call
#define StartPlayScene ov020_021df1f8_usa_call
#define PlayStage_SetUp ov020_021df268_usa_call
#define PlayStage_PrepareSession ov020_021df288_usa_call
#define PlayStage_OnRoundStart ov020_021df28c_usa_call
#define PlayStage_UpdateRoundStart ov020_021df290_usa_call
#define PlayStage_ShowScore ov020_021df294_usa_call
#define PlayStage_OnCommand ov020_021df298_usa_call
#define PlayStage_UpdateCommand ov020_021df29c_usa_call
#define PlayStage_OnPlay ov020_021df2a0_usa_call
#define PlayStage_UpdatePlay ov020_021df2a4_usa_call
#define PlayStage_OnTimeUp ov020_021df2a8_usa_call
#define PlayStage_UpdateTimeUp ov020_021df2ac_usa_call
#define PlayStage_OnResult ov020_021df2b0_usa_call
#define PlayStage_UpdateResult ov020_021df2b4_usa_call
#define PlayStage_OnWon ov020_021df2b8_usa_call
#define PlayStage_OnLost ov020_021df2bc_usa_call
#define PlayStage_OnWonLife ov020_021df2c0_usa_call
#define PlayStage_UpdateWonOutro ov020_021df2c4_usa_call
#define PlayStage_UpdateLostOutro ov020_021df2c8_usa_call
#define PlayStage_UpdateWonLifeOutro ov020_021df2cc_usa_call
#define PlayStage_OnSpeedUp ov020_021df2d0_usa_call
#define PlayStage_UpdateSpeedUp ov020_021df2d4_usa_call
#define PlayStage_OnBoss ov020_021df2d8_usa_call
#define gActiveMessageVtable target_020c07b4
#define ConstructDisplayContainer target_0200fe84
#define StartSceneBase target_0203566c
#define InitPlayScene target_021df314
/* NAMES END */
#include "wwdiy/microgame_play.h"

extern "C" {
extern void *gActiveMessageVtable[];
void ConstructDisplayContainer(void *);
void StartSceneBase(MicrogamePlay *play);
void InitPlayScene(MicrogamePlay *play);
}

/* Constructor of a text label (score headings, the command's text ...). */
extern "C" PlayLabel *ConstructPlayLabel(PlayLabel *label) {
  ConstructDisplayContainer(label);
  label->vtable = gActiveMessageVtable;
  label->highlighted = 0;
  return label;
}

/* The scene's start: the base's setup, then the play scene's own. */
extern "C" void StartPlayScene(MicrogamePlay *play) {
  StartSceneBase(play);
  InitPlayScene(play);
}

/* The hooks a stage (ov021-ov026) overrides to draw its part of a play
 * session. The play scene itself draws nothing there. Each comment gives
 * the hook's name in MicrogamePlayScene (wwdiy/microgame_play.h). */
extern "C" void PlayStage_SetUp(void) {}  /* setUp */
extern "C" void PlayStage_PrepareSession(void) {}  /* prepareSession */
extern "C" void PlayStage_OnRoundStart(void) {}  /* onRoundStart */
extern "C" void PlayStage_UpdateRoundStart(void) {}  /* updateRoundStart */
extern "C" void PlayStage_ShowScore(void) {}  /* showScore */
extern "C" void PlayStage_OnCommand(void) {}  /* onCommand */
extern "C" void PlayStage_UpdateCommand(void) {}  /* updateCommand */
extern "C" void PlayStage_OnPlay(void) {}  /* onPlay */
extern "C" void PlayStage_UpdatePlay(void) {}  /* updatePlay */
extern "C" void PlayStage_OnTimeUp(void) {}  /* onTimeUp */
extern "C" void PlayStage_UpdateTimeUp(void) {}  /* updateTimeUp */
extern "C" void PlayStage_OnResult(void) {}  /* onResult */
extern "C" void PlayStage_UpdateResult(void) {}  /* updateResult */
extern "C" void PlayStage_OnWon(void) {}  /* onWon */
extern "C" void PlayStage_OnLost(void) {}  /* onLost */
extern "C" void PlayStage_OnWonLife(void) {}  /* onWonLife */
extern "C" void PlayStage_UpdateWonOutro(void) {}  /* updateWonOutro */
extern "C" void PlayStage_UpdateLostOutro(void) {}  /* updateLostOutro */
extern "C" void PlayStage_UpdateWonLifeOutro(void) {}  /* updateWonLifeOutro */
extern "C" void PlayStage_OnSpeedUp(void) {}  /* onSpeedUp */
extern "C" void PlayStage_UpdateSpeedUp(void) {}  /* updateSpeedUp */
extern "C" void PlayStage_OnBoss(void) {}  /* onBoss */
