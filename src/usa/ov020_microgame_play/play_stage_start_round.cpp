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
